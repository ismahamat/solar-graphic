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
uniform sampler2D u_diffuseTex;

void main() {
    vec3 N = normalize(v_normal);
    vec3 V = normalize(u_cameraPos - v_worldPos);
    vec3 L = normalize(u_lightPos - v_worldPos);
    vec3 H = normalize(L + V);

    vec3 albedo = u_matDiffuse;
    if (u_useTexture) {
        albedo *= texture2D(u_diffuseTex, v_uv).rgb;
    }

    if (u_isSun) {
        gl_FragColor = vec4(albedo * 3.2, 1.0);
        return;
    }

    float ndotl = max(dot(N, L), 0.0);
    float specPower = pow(max(dot(N, H), 0.0), max(u_shininess, 1.0));

    vec3 ambientHemi = mix(u_ambientBottom, u_ambientTop, N.y * 0.5 + 0.5);
    vec3 indirect = ambientHemi * (u_matAmbient + 0.45 * albedo);
    vec3 diffuse = albedo * ndotl * u_lightColor;
    vec3 specular = u_matSpecular * specPower * u_lightColor;

    float fresnel = pow(1.0 - max(dot(N, V), 0.0), 3.0);
    vec3 backLight = fresnel * vec3(0.25, 0.32, 0.55);

    gl_FragColor = vec4(indirect + diffuse + specular + backLight, 1.0);
}
