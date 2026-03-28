#version 330 core
out vec4 FragColor;

in vec3 color;
in vec2 texCoord;

uniform sampler2D tex0;
uniform vec3 customColor;

void main()
{
   //FragColor = texture(tex0, texCoord);
   FragColor = mix(texture(tex0, texCoord), vec4(customColor, 1.0f), 0.5f);
}