#pragma once


#include "HalfAngleSlicing.h"



// global variables 




GLuint shaderProgramObject_TextureSlicer = 0;
GLuint shaderProgramObject_SlicerShadow = 0;
GLuint shaderProgramObject_Flat = 0;
GLuint shaderProgramObject_Quad = 0;

// function defintions for 


void Initialize_HalfAngleSlicing(void)
{
	// local:

	// code:

	LoadShaders_TextureSlicer();
	LoadShaders_Slicer_Shadow();
	LoadShaders_Flat();
	LoadShaders_Quad();


}



void LoadShaders_TextureSlicer(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	GLint status;
	GLint infoLogLength;
	char* Log = NULL;

	// code:

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\textureSlicer.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\textureSlicer.fs.glsl", FRAGMENT);


	shaderProgramObject_TextureSlicer = glCreateProgram();

	glAttachShader(shaderProgramObject_TextureSlicer, vertexShaderObject);
	glAttachShader(shaderProgramObject_TextureSlicer, fragmentShaderObject);

	// pre Linking binding code has been MOVED BELOW

	if (LinkShaderProgramObject(shaderProgramObject_TextureSlicer) == FALSE)
	{
		PrintLog("shaderProgramObject_TextureSlicer Linking FAILED \n");
	}
	else
	{
		PrintLog("shaderProgramObject_TextureSlicer Linking Successful \n");
	}


}

void LoadShaders_Slicer_Shadow(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	GLint status;
	GLint infoLogLength;
	char* Log = NULL;

	// code:

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\SlicerShadow.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\SlicerShadow.fs.glsl", FRAGMENT);


	shaderProgramObject_SlicerShadow = glCreateProgram();

	glAttachShader(shaderProgramObject_SlicerShadow, vertexShaderObject);
	glAttachShader(shaderProgramObject_SlicerShadow, fragmentShaderObject);

	// pre Linking binding code has been MOVED BELOW

	if (LinkShaderProgramObject(shaderProgramObject_SlicerShadow) == FALSE)
	{
		PrintLog("shaderProgramObject_SlicerShadow Linking FAILED \n");
	}
	else
	{
		PrintLog("shaderProgramObject_SlicerShadow Linking Successful \n");
	}
}

void LoadShaders_Flat(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	GLint status;
	GLint infoLogLength;
	char* Log = NULL;

	// code:

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\Flat.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\Flat.fs.glsl", FRAGMENT);


	shaderProgramObject_Flat = glCreateProgram();

	glAttachShader(shaderProgramObject_Flat, vertexShaderObject);
	glAttachShader(shaderProgramObject_Flat, fragmentShaderObject);

	// pre Linking binding code has been MOVED BELOW

	if (LinkShaderProgramObject(shaderProgramObject_Flat) == FALSE)
	{
		PrintLog("shaderProgramObject_Flat Linking FAILED \n");
	}
	else
	{
		PrintLog("shaderProgramObject_Flat Linking Successful \n");
	}
}

void LoadShaders_Quad(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	GLint status;
	GLint infoLogLength;
	char* Log = NULL;

	// code:

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\Quad.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\HalfAngleSlicing\\Quad.fs.glsl", FRAGMENT);


	shaderProgramObject_Quad = glCreateProgram();

	glAttachShader(shaderProgramObject_Quad, vertexShaderObject);
	glAttachShader(shaderProgramObject_Quad, fragmentShaderObject);

	// pre Linking binding code has been MOVED BELOW

	if (LinkShaderProgramObject(shaderProgramObject_Quad) == FALSE)
	{
		PrintLog("shaderProgramObject_Quad Linking FAILED \n");
	}
	else
	{
		PrintLog("shaderProgramObject_Quad Linking Successful \n");
	}
}

void setup_VAO_VBO_data(void)
{
	// local:

	// code:

}
void setup_FBO_data(void)
{
	// local:

	// code:

}

void Uninitialize_HalfAngleSlicing(void)
{
	// local:

	// code:

}

