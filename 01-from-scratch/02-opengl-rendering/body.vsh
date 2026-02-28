#version 430

layout (location = 0) in vec3 qt_Psition;

uniform mat4 qt_Projection;

void main(void)
{
    gl_Position = qt_Projection * vec4(qt_Psition, 1.0);
}
