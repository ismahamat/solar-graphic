#version 120

varying vec3 v_worldPos;
varying vec3 v_normal;
varying vec2 v_uv;

uniform vec3 u_cameraPos;
uniform vec3 u_lightPos;
uniform vec3 u_lightColor;
uniform vec3 u_ambientTop;
uniform vec3 u_ambientBottom;

uniform vec3 u_matAmbient;
uniform vec3 u_matDiffuse;
uniform vec3 u_matSpecular;
uniform float u_shininess;
uniform bool u_useTexture;
uniform bool u_isSun;
uniform int u_renderMode;
uniform float u_time;
uniform vec3 u_atmosphereColor;
uniform float u_atmosphereStrength;
uniform float u_specularBoost;
uniform sampler2D u_diffuseTex;
uniform samplerCube u_skybox;

float luminance(vec3 c) {
    return dot(c, vec3(0.2126, 0.7152, 0.0722));
}

void main() {
    vec3 N = normalize(v_normal);
    vec3 V = normalize(u_cameraPos - v_worldPos);
    vec3 L = normalize(u_lightPos - v_worldPos);
    vec3 H = normalize(L + V);

    vec3 albedo = u_matDiffuse;
    float alpha = 1.0;
    if (u_useTexture) {
        vec4 texel = texture2D(u_diffuseTex, v_uv);
        albedo *= texel.rgb;
        alpha = texel.a;
        if (alpha < 0.03) discard;
    }

    if (u_isSun) {
        float flow = sin((v_uv.x + u_time * 0.018) * 58.0) * 0.5 + 0.5;
        float cells = sin((v_uv.y - u_time * 0.012) * 91.0 + flow * 2.6) * 0.5 + 0.5;
        float plasma = mix(flow, cells, 0.45);
        vec3 corona = vec3(1.0, 0.55, 0.08) * pow(1.0 - max(dot(N, V), 0.0), 2.1);
        gl_FragColor = vec4(albedo * (2.45 + plasma * 1.15) + corona * 1.6, alpha);
        return;
    }

    float ndotl = max(dot(N, L), 0.0);
    float specPower = pow(max(dot(N, H), 0.0), max(u_shininess, 1.0));

    vec3 ambientHemi = mix(u_ambientBottom, u_ambientTop, N.y * 0.5 + 0.5);
    vec3 diffuseIndirect = ambientHemi * (u_matAmbient + 0.45 * albedo);
    vec3 diffuseDirect = albedo * ndotl * u_lightColor;
    float waterMask = clamp((albedo.b - albedo.r * 0.65 - albedo.g * 0.20) * 2.4, 0.0, 1.0);
    float iceMask = smoothstep(0.64, 0.92, luminance(albedo));
    float specMask = clamp(waterMask + iceMask * 0.28, 0.0, 1.0);
    vec3 specularDirect = u_matSpecular * specPower * u_lightColor * (1.0 + u_specularBoost * specMask);
    vec3 specularIndirect = vec3(0.0);

    if (u_renderMode == 1) {
        float softRim = pow(1.0 - max(dot(N, V), 0.0), 2.8);
        vec3 dustyAir = u_atmosphereColor * softRim * u_atmosphereStrength * (0.25 + 0.75 * ndotl);
        gl_FragColor = vec4(diffuseIndirect + diffuseDirect + dustyAir, alpha);
        return;
    }

    if (u_renderMode == 2) {
        vec3 R = reflect(-V, N);
        vec3 env = textureCube(u_skybox, R).rgb;
        specularIndirect = env * u_matSpecular * (0.45 + u_specularBoost * 0.35);
    }

    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 2.55);
    float terminator = smoothstep(-0.18, 0.72, ndotl);
    vec3 atmosphere = u_atmosphereColor * fresnel * u_atmosphereStrength * (0.22 + 0.78 * terminator);
    vec3 backLight = fresnel * vec3(0.08, 0.11, 0.18);
    vec3 nightAir = u_atmosphereColor * pow(fresnel, 1.6) * u_atmosphereStrength * (1.0 - terminator) * 0.18;

    gl_FragColor = vec4(diffuseIndirect + specularIndirect + diffuseDirect + specularDirect + atmosphere + backLight + nightAir, alpha);
}
