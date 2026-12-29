#version 460 core

smooth in vec2 oTexcoords;

uniform sampler2D textureMap;

layout(location=0) out vec4 FragColor;

void main()
{ 
	FragColor =  texture(textureMap, oTexcoords);
}

