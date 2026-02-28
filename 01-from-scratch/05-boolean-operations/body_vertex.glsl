#version 430

layout (location = 0) in vec3 qt_Position;
layout (location = 1) in vec3 qt_Normal;

uniform mat4 qt_Projection;

out vec3 normal;

void main(void)
{
    gl_Position = qt_Projection * vec4(qt_Position, 1.0);
    normal = qt_Normal;
}
