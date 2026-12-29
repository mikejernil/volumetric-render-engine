#version 460 core
  
layout(location=0) in vec2 aPosition;

smooth out vec2 oTexcoords;


void main()
{ 	 
	//get clipspace position by using the object space vertex position
	gl_Position = vec4(aPosition.xy*2.0-1.0,0,1); 

	oTexcoords = aPosition; 
}
