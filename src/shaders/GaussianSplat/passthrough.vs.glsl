#version 460 core
  
layout(location=0) in vec2 aPosition;
smooth out vec2 oTexcoords;

void main()
{ 	 
	//get clipspace position from the given object space vertex position
	gl_Position = vec4(aPosition*2-1.0,0,1);

	oTexcoords = aPosition;
}
