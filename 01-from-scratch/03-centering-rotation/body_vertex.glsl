#version 430

layout (location = 0) in vec3 qt_Position;

uniform mat4 qt_Projection;

void main(void)
{
    gl_Position = qt_Projection * vec4(qt_Position, 1.0);
}
