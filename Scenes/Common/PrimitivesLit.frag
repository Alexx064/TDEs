#version 330 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec4 Color = vec4(1.0, 1.0, 1.0, 1.0);
uniform vec3 LightPos = vec3(15.0, 25.0, 20.0);
uniform vec3 ViewPos = vec3(0.0, 5.0, 15.0);
uniform float AmbientStrength = 0.35;
uniform bool UseLighting = true;

void main()
{
    if (!UseLighting)
    {
        FragColor = Color;
        return;
    }

    vec3 norm = normalize(Normal);
    vec3 lightDir = normalize(LightPos - FragPos);

    float diff = max(dot(norm, lightDir), 0.0);

    vec3 viewDir = normalize(ViewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0) * 0.25;

    vec3 result = (AmbientStrength + diff * 0.75 + spec) * Color.rgb;
    FragColor = vec4(result, Color.a);
}
