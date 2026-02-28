#version 430

in vec3 normal;

void main(void)
{
    vec3 lightDirection = normalize(vec3(1, 3, 4));
    float light = max(dot(lightDirection, normal), 0.2);
    vec3 color = vec3(0.2, 0.8, 0.2);
    gl_FragColor = vec4(color * light, 1.0);
}
