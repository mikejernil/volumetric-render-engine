#pragma oncetextureVolumeUniform_Slicer1

#include "GaussianSplat.h"





//: global variables:


GLuint shaderProgramObject_Splatting=0;
GLuint modelViewProjectionUniform_Splatting=0;
GLuint textureVolumeUniform_Splatting=0;

// function definitions:

int Initialize_Splatting(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	// code:

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\splatting.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\splatting.fs.glsl", FRAGMENT);

	shaderProgramObject_Splatting = glCreateProgram();

	glAttachShader(shaderProgramObject_Splatting, vertexShaderObject);
	glAttachShader(shaderProgramObject_Splatting, fragmentShaderObject);


	if (LinkShaderProgramObject(shaderProgramObject_Splatting)==FALSE)
	{
		PrintLog("Splatting   Linking FAILED \n");
	}
	else
	{
		PrintLog("Splatting   Linking Successful \n");
	}

	///*glUseProgram(shaderProgramObject_Splatting);
	//glBindAttribLocation(shaderProgramObject_Splatting, ATTRIBUTE_POSITION, "aPosition");
	//modelViewProjectionUniform_Splatting = glGetUniformLocation(shaderProgramObject_Splatting, "u_MVPMatrix");
	//textureVolumeUniform_Splatting = glGetUniformLocation(shaderProgramObject_Splatting, "u_Volume3DSampler");
	//glUniform1i(textureVolumeUniform_Splatting, 0);
	//glUseProgram(0);*/


	return (0);
}

void Initialize_Splatting_Geometry(void)
{
	// code:
	

}

void Render_SplattingOutput(void)
{
	// local:

	// code:

}

void Update_SplattingOutput(void)
{
	// code:

}

void Uninitialize_Splatting(void)
{
	// code:



	UninitializeShaders(shaderProgramObject_Splatting);

}


