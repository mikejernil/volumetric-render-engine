
#version 460 core


layout(location = 0) in vec3 aPosition;	//object space vertex position
layout(location = 1) in vec3 aNormal;	//object space vertex normal
   
//uniforms
uniform mat4 uModelViewMatrix;			//modelview matrix
uniform mat3 uNormalMatrix;				//normal matrix
uniform mat4 uProjectionMatrix;				//projection matrix		
uniform float uSplatSize;	//splat size

smooth out vec3 oNormal;	//output eye space normal

void main()
{    
	vec4 eyePosition = uModelViewMatrix*vec4(aPosition,1);
	
	//get the splat size by using the eye space vertex z component
	gl_PointSize = 2*uSplatSize/-eyePosition.z; 
	
	gl_Position = uProjectionMatrix * eyePosition; 

    oNormal = uNormalMatrix*aNormal;
}

