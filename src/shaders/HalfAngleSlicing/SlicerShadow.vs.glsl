//SlicerShadow.vs


#version 460 core

layout (location = 0) in vec3 aPosition;

uniform mat4 u_MVPMatrix;
uniform mat4 u_ShadowMatrix; // S 

smooth out vec3 oTexCoords;
smooth out vec4 oShadowTexSampling_TexCoords; // the shadow texture sampling coordinates

void main()
{
	// STEP 3:
	oShadowTexSampling_TexCoords = u_ShadowMatrix * vec4(aPosition,1.0);

	// STEP 1:
	gl_Position = u_MVPMatrix * vec4(aPosition, 1.0); //clip space position

	// STEP 2:
	oTexCoords = aPosition + vec3(0.5); //3D volume sampling texture coordinates

}



