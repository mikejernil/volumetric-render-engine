#version 460 core

smooth in vec2 oTexcoords;

uniform sampler2D textureMap;

layout(location=0) out vec4 FragColor;

void main()
{ 
	FragColor =  texture(textureMap, oTexcoords);
	//FragColor = vec4(0.5,0.7,1.0,1.0);
}

