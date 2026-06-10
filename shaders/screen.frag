#version 120

varying vec2 v_uv;
uniform sampler2D u_scene;
uniform float u_exposure;
uniform float u_vignette;

void main() {
    vec3 hdr = texture2D(u_scene, v_uv).rgb;
    vec3 mapped = vec3(1.0) - exp(-hdr * u_exposure);

    vec2 p = v_uv * 2.0 - 1.0;
    float vig = 1.0 - dot(p, p) * u_vignette;
    mapped *= clamp(vig, 0.55, 1.0);

    vec3 gamma = pow(mapped, vec3(1.0 / 2.2));
    gl_FragColor = vec4(gamma, 1.0);
}
