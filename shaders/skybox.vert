#version 120

attribute vec3 a_position;

uniform mat4 u_view;
uniform mat4 u_projection;

varying vec3 v_dir;

void main() {
    v_dir = a_position;
    mat4 viewNoTranslation = u_view;
    viewNoTranslation[3][0] = 0.0;
    viewNoTranslation[3][1] = 0.0;
    viewNoTranslation[3][2] = 0.0;
    vec4 p = u_projection * viewNoTranslation * vec4(a_position, 1.0);
    gl_Position = p.xyww;
}
