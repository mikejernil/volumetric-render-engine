//Quad.vs


#version 460 core

layout (location = 0) in vec2 aPosition; //object space vertex position

smooth out vec2 oTexCoords; //interpolated varying from the vertex shader

void main()
{
	gl_Position = vec4(aPosition.xy * 2.0-1.0,0.0, 1.0); //get the clipspace position

	oTexCoords = aPosition; 	//use the object space vertex position as texture cooridnate
}



