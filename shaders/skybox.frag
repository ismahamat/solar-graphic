#version 120

varying vec3 v_dir;
uniform samplerCube u_skybox;

void main() {
    vec3 col = textureCube(u_skybox, v_dir).rgb;
    col = pow(col, vec3(1.15));
    gl_FragColor = vec4(col * 0.95, 1.0);
}
