#pragma once

#include "GaussianSplat.h"





//: global variables:


GLuint shaderProgramObject_Splatting = 0;
GLuint modelViewUniform_Splatting = 0;
GLuint projectionMatrixUniform_Splatting = 0;
GLuint normalMatrixUniform_Splatting = 0;
GLuint splatSizeUniform_Splatting = 0;

GLuint textureVolumeUniform_Splatting = 0;

int XDIM_Splatting = 0;
int YDIM_Splatting = 0;
int ZDIM_Splatting = 0;

GLubyte* pVolume_Splatting = NULL;
GLubyte isoValue_Splat;

int X_SAMPLING_DST = 0;
int Y_SAMPLING_DST = 0;
int Z_SAMPLING_DST = 0;

glm::vec3 invDim_Splat = glm::vec3(0.0f);

std::vector<Vertex_Splat> verticesSplat;
glm::vec3 scaleValues = glm::vec3(0.0f);


GLuint volumeSplatterVBO = 0;
GLuint volumeSplatterVAO = 0;



GLuint shaderProgramObject_GaussH = 0;
GLuint shaderProgramObject_GaussV = 0;
GLuint shaderProgramObject_Quad = 0;

GLuint textureMapGH_Uniform = 0;
GLuint textureMapGV_Uniform = 0;

GLuint modelViewUniform_Quad = 0;
GLuint textureMapQuad_Uniform = 0;

//filter FBO and normal FBO and renderbuffer IDs
GLuint filterFBOID = 0;
GLuint fboID = 0;
GLuint rboID = 0;

//blur texture IDs
GLuint blurTexID[2] = {0,0};
//colour attachment texture ID
GLuint texID = 0;

//quad vertex array and vertex buffer object IDs
GLuint quadVAOID = 0;
GLuint quadVBOID = 0;
GLuint quadIndicesID = 0;

int WIDTH = 1707;
int HEIGHT = 1067;

//number of times to down sample
int DOWN_SAMPLE = 2;
//down sampled image size
int IMAGE_WIDTH = WIDTH / DOWN_SAMPLE;
int IMAGE_HEIGHT = HEIGHT / DOWN_SAMPLE;

// function definitions:

void LoadVolume(const std::string volume_data_)
{
	// prototype:
	void uninitialize(void);

	// code:

	std::ifstream infile(volume_data_.c_str(), std::ios_base::binary);

	if (infile.good())
	{
		pVolume_Splatting = new GLubyte[XDIM_Splatting * YDIM_Splatting * ZDIM_Splatting];
		infile.read(reinterpret_cast<char*>(pVolume_Splatting), XDIM_Splatting * YDIM_Splatting * ZDIM_Splatting * sizeof(GLubyte));
		infile.close();

		PrintLog(" Success in Loading the Volume for Splatting : %s \n", volume_data_.c_str());
	}
	else
	{
		PrintLog(" Failed to Load the Volume for Splatting : %s \n", volume_data_.c_str());
		uninitialize();
		return;
	}
}

void SetIsosurfaceValue_forSplatting(const GLubyte value)
{
	isoValue_Splat = value;
}

void SetNumSamplingVoxels_forSplat(const int x, const int y, const int z)
{
	X_SAMPLING_DST = x;
	Y_SAMPLING_DST = y;
	Z_SAMPLING_DST = z;
}


GLubyte SampleVolume(const int x, const int y, const int z)
{
	// code:
	int index = (x + (y * XDIM_Splatting)) + z * (XDIM_Splatting * YDIM_Splatting);

	if (index < 0)
		index = 0;

	if (index >= XDIM_Splatting * YDIM_Splatting * ZDIM_Splatting)
		index = (XDIM_Splatting * YDIM_Splatting * ZDIM_Splatting) - 1;

	return (pVolume_Splatting[index]);
}

glm::vec3 GetNormal(const int x, const int y, const int z)
{
	// code:
	glm::vec3 N;

	N.x = (SampleVolume(int(x - scaleValues.x), y, z) - SampleVolume(int(x + scaleValues.x), y, z)) / (2 * scaleValues.x);
	N.y = (SampleVolume(x, int(y - scaleValues.y), z) - SampleVolume(x, int(y + scaleValues.y), z)) / (2 * scaleValues.y);
	N.z = (SampleVolume(x, y, int(z - scaleValues.z)) - SampleVolume(x, y, int(z + scaleValues.z))) / (2 * scaleValues.z);

	return (glm::normalize(N));
}

void SampleVoxel(const int x, const int y, const int z)
{
	// code:
	GLubyte data = SampleVolume(x, y, z);
	if (data > isoValue_Splat)
	{
		Vertex_Splat v;
		v.pos.x = (float)x;
		v.pos.y = (float)y;
		v.pos.z = (float)z;
		v.normal = GetNormal(x, y, z);
		v.pos *= invDim_Splat;
		verticesSplat.push_back(v);
	}
}

void SplatVolume(void)
{
	// code:

	verticesSplat.clear();
	const unsigned int dx = XDIM_Splatting / X_SAMPLING_DST;
	const unsigned int dy = YDIM_Splatting / Y_SAMPLING_DST;
	const unsigned int dz = ZDIM_Splatting / Z_SAMPLING_DST;

	verticesSplat.reserve((X_SAMPLING_DST + 1) * (Y_SAMPLING_DST + 1) * (Z_SAMPLING_DST + 1));

	scaleValues = glm::vec3(dx, dy, dz);
	for (unsigned int z = 0; z < ZDIM_Splatting; z += dz) {
		for (unsigned int y = 0; y < YDIM_Splatting; y += dy) {
			for (unsigned int x = 0; x < XDIM_Splatting; x += dx) {
				SampleVoxel(x, y, z);
			}
		}
	}

}

void SetupSplatting(int XDIM_,int YDIM_,int ZDIM_)
{
	// code:

	
	//# DONE ////splatter = new VolumeSplatter();
	XDIM_Splatting = XDIM_;
	YDIM_Splatting = YDIM_;
	ZDIM_Splatting = ZDIM_;
	pVolume_Splatting = NULL;

	//# DONE //////splatter->SetVolumeDimensions(256, 256, 256);
	invDim_Splat.x = 1.0f / XDIM_;
	invDim_Splat.y = 1.0f / YDIM_;
	invDim_Splat.z = 1.0f / ZDIM_;


	//# DONE ////////splatter->LoadVolume(volume_file);
	LoadVolume("./resources/model/Engine256.raw");



	//# DONE //////////splatter->SetIsosurfaceValue(40);
	SetIsosurfaceValue_forSplatting(40);

	//# DONE //////////	//splatter->SetNumSamplingVoxels(64, 64, 64);
	SetNumSamplingVoxels_forSplat(64, 64, 64);

	//# DONE //////////	//splatter->SplatVolume();
	SplatVolume();

	PrintLog(" Total No of Vertices : %zu ",GetTotalVertices());

	Initialize_Splatting_Geometry();

}

int Initialize_Splatting(void)
{
	// prototype:
	void uninitialize(void);

	// local:

	GLuint vertexShaderObject;
	GLuint fragmentShaderObject;

	GLuint vertexShaderObj_Passthrough;
	GLuint fragmentShaderObj_GaussH;
	GLuint fragmentShaderObj_GaussV;

	GLuint vertexShaderObj_Quad;
	GLuint fragmentShaderObj_Quad;


	// code:

	SetupSplatting(256,256,256);

	vertexShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\splatting.vs.glsl", VERTEX);
	fragmentShaderObject = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\splatting.fs.glsl", FRAGMENT);

	shaderProgramObject_Splatting = glCreateProgram();

	glAttachShader(shaderProgramObject_Splatting, vertexShaderObject);
	glAttachShader(shaderProgramObject_Splatting, fragmentShaderObject);

	glBindAttribLocation(shaderProgramObject_Splatting, ATTRIBUTE_POSITION, "aPosition");
	glBindAttribLocation(shaderProgramObject_Splatting, ATTRIBUTE_NORMAL, "aNormal");

	if (LinkShaderProgramObject(shaderProgramObject_Splatting)==FALSE)
	{
		PrintLog("Splatting   Linking FAILED \n");
		uninitialize();
	}
	else
	{
		PrintLog("Splatting   Linking Successful \n");
	}

	glUseProgram(shaderProgramObject_Splatting);
	{
		
		modelViewUniform_Splatting = glGetUniformLocation(shaderProgramObject_Splatting, "uModelViewMatrix");
		normalMatrixUniform_Splatting= glGetUniformLocation(shaderProgramObject_Splatting, "uNormalMatrix");
		projectionMatrixUniform_Splatting= glGetUniformLocation(shaderProgramObject_Splatting, "uProjectionMatrix");
		splatSizeUniform_Splatting= glGetUniformLocation(shaderProgramObject_Splatting, "uSplatSize");
		glUniform1i(splatSizeUniform_Splatting, (float)256/64);
	}
	glUseProgram(0);


	/******** GAUSSIAN HORIZONTAL ********/
	vertexShaderObj_Passthrough = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\passthrough.vs.glsl", VERTEX);
	fragmentShaderObj_GaussH = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\GaussH.fs.glsl", FRAGMENT);

	shaderProgramObject_GaussH = glCreateProgram();

	glAttachShader(shaderProgramObject_GaussH, vertexShaderObj_Passthrough);
	glAttachShader(shaderProgramObject_GaussH, fragmentShaderObj_GaussH);

	glBindAttribLocation(shaderProgramObject_GaussH, ATTRIBUTE_POSITION, "aPosition");

	if (LinkShaderProgramObject(shaderProgramObject_GaussH) == FALSE)
	{
		PrintLog("shaderProgramObject_GaussH   Linking FAILED \n");
		uninitialize();
	}
	else
	{
		PrintLog("shaderProgramObject_GaussH   Linking Successful \n");
	}

	glUseProgram(shaderProgramObject_GaussH);
	{
		textureMapGH_Uniform = glGetUniformLocation(shaderProgramObject_GaussH, "textureMap");
		glUniform1i(textureMapGH_Uniform, 1);
	}
	glUseProgram(0);


	/******** GAUSSIAN VERTICAL ********/

	////vertexShaderObj_Passthrough = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\passthrough.vs.glsl", VERTEX);
	fragmentShaderObj_GaussV= CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\GaussV.fs.glsl", FRAGMENT);

	shaderProgramObject_GaussV = glCreateProgram();

	glAttachShader(shaderProgramObject_GaussV, vertexShaderObj_Passthrough);
	glAttachShader(shaderProgramObject_GaussV, fragmentShaderObj_GaussV);

	glBindAttribLocation(shaderProgramObject_GaussV, ATTRIBUTE_POSITION, "aPosition");

	if (LinkShaderProgramObject(shaderProgramObject_GaussV) == FALSE)
	{
		PrintLog("shaderProgramObject_GaussV   Linking FAILED \n");
		uninitialize();
	}
	else
	{
		PrintLog("shaderProgramObject_GaussV   Linking Successful \n");
	}

	glUseProgram(shaderProgramObject_GaussV);
	{
		textureMapGV_Uniform = glGetUniformLocation(shaderProgramObject_GaussV, "textureMap");
		glUniform1i(textureMapGV_Uniform, 0);
	}
	glUseProgram(0);

	
	/******** GAUSSIAN QUAD ********/
	vertexShaderObj_Quad = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\quad.vs.glsl", VERTEX);
	fragmentShaderObj_Quad = CreateAndCompileShaderObjects(".\\src\\shaders\\GaussianSplat\\quad.fs.glsl", FRAGMENT);

	shaderProgramObject_Quad = glCreateProgram();

	glAttachShader(shaderProgramObject_Quad, vertexShaderObj_Quad);
	glAttachShader(shaderProgramObject_Quad, fragmentShaderObj_Quad);

	glBindAttribLocation(shaderProgramObject_Quad, ATTRIBUTE_POSITION, "aPosition");

	if (LinkShaderProgramObject(shaderProgramObject_Quad) == FALSE)
	{
		PrintLog("shaderProgramObject_Quad   Linking FAILED \n");
		uninitialize();
	}
	else
	{
		PrintLog("shaderProgramObject_Quad   Linking Successful \n");
	}

	glUseProgram(shaderProgramObject_Quad);
	{
		modelViewUniform_Quad = glGetUniformLocation(shaderProgramObject_Quad, "uModelViewMatrix");
		textureMapQuad_Uniform = glGetUniformLocation(shaderProgramObject_Quad, "textureMap");
		glUniform1i(textureMapQuad_Uniform, 2);
	}
	glUseProgram(0);

	//enable depth test and culling
	glEnable(GL_DEPTH_TEST);
	//glEnable(GL_CULL_FACE);
	
	//enable vertex shader to change the point size by writing to gl_PointSize register
	glEnable(GL_VERTEX_PROGRAM_POINT_SIZE);

	//setup filtering fbo
	glGenFramebuffers(1, &filterFBOID);
	glBindFramebuffer(GL_FRAMEBUFFER, filterFBOID);

	//generate two blur textures and bind to texture unit 1 and 2
	//these are attached to colour attachment 0 and 1 respectively
	glGenTextures(2, blurTexID);
	for (int i = 0; i < 2; i++) {
		glActiveTexture(GL_TEXTURE1 + i);
		glBindTexture(GL_TEXTURE_2D, blurTexID[i]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0 + i, GL_TEXTURE_2D, blurTexID[i], 0);
	}

	//check framebuffer completeness status
	GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

	if (status == GL_FRAMEBUFFER_COMPLETE)
	{
		PrintLog("Filtering FBO setup successful.\n\n");
	}
	else
	{
		PrintLog("Problem in Filtering FBO setup.\n\n");
		uninitialize();
	}

	//setup the scene FBO with a render buffer object (RBO)
	glGenFramebuffers(1, &fboID);
	glGenRenderbuffers(1, &rboID);

	//generate the colour texture for attachment
	glGenTextures(1, &texID);
	//bind the FBO and RBO
	glBindFramebuffer(GL_FRAMEBUFFER, fboID);
	glBindRenderbuffer(GL_RENDERBUFFER, rboID);
	//bind the texture to texture unit 0
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, texID);

	//set texture parameters
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	//allocate the texture object
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA32F, IMAGE_WIDTH, IMAGE_HEIGHT, 0, GL_RGBA, GL_FLOAT, NULL);


	//bind texture as FBO attachment at colour attachment 0
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, texID, 0);
	//bind the render buffer as depth attachment
	glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, rboID);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT32, IMAGE_WIDTH, IMAGE_HEIGHT);

	//check for FBO completeness
	status = glCheckFramebufferStatus(GL_FRAMEBUFFER);

	if (status == GL_FRAMEBUFFER_COMPLETE)
	{
		PrintLog("Offscreen rendering FBO setup successful.\n\n\n");
	}
	else
	{
		PrintLog("Problem in offscreen rendering FBO setup.\n\n\n");
		uninitialize();
		/*return;*/
	}

	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	PrintLog("********* end of FBO Setup *********** \n");


	//setup the quad vertices
	glm::vec2 quadVerts[4];
	quadVerts[0] = glm::vec2(0, 0);
	quadVerts[1] = glm::vec2(1, 0);
	quadVerts[2] = glm::vec2(1, 1);
	quadVerts[3] = glm::vec2(0, 1);

	//setup quad indices
	GLushort indices[6] = { 0,1,2,0,2,3 };

	//setup quad vertex array and vertex buffer objects
	glGenVertexArrays(1, &quadVAOID);
	glGenBuffers(1, &quadVBOID);
	glGenBuffers(1, &quadIndicesID);

	glBindVertexArray(quadVAOID);
	glBindBuffer(GL_ARRAY_BUFFER, quadVBOID);
	//pass quad vertices to vertex buffer object
	glBufferData(GL_ARRAY_BUFFER, sizeof(quadVerts), &quadVerts[0], GL_STATIC_DRAW);

	//enable vertex attrib array for position
	glEnableVertexAttribArray(ATTRIBUTE_POSITION);
	glVertexAttribPointer(ATTRIBUTE_POSITION, 2, GL_FLOAT, GL_FALSE, 0, 0);

	//pass quad indices to element array buffer
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, quadIndicesID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, 6 * sizeof(GLushort), &indices[0], GL_STATIC_DRAW);

	glBindVertexArray(0);

	PrintLog("********* end of Buffers Setup and Initialize *********** \n");

	return (0);
}

size_t GetTotalVertices()
{
	return verticesSplat.size();
}
Vertex_Splat* GetVertexPointer()
{
	return  &verticesSplat[0];
}

void Initialize_Splatting_Geometry(void)
{
	// code:

	glGenVertexArrays(1, &volumeSplatterVAO);
	glGenBuffers(1, &volumeSplatterVBO);

	glBindVertexArray(volumeSplatterVAO);
	{
		glBindBuffer(GL_ARRAY_BUFFER, volumeSplatterVBO);
		glBufferData(GL_ARRAY_BUFFER, GetTotalVertices() * sizeof(Vertex_Splat), GetVertexPointer(), GL_STATIC_DRAW);
		glEnableVertexAttribArray(ATTRIBUTE_POSITION);
		glVertexAttribPointer(ATTRIBUTE_POSITION, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex_Splat), 0);

		glEnableVertexAttribArray(ATTRIBUTE_NORMAL);
		glVertexAttribPointer(ATTRIBUTE_NORMAL, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex_Splat), (const GLvoid*)offsetof(Vertex_Splat, normal));

		glBindBuffer(GL_ARRAY_BUFFER, 0);
	}
	glBindVertexArray(0);

	if (volumeSplatterVAO)
	{
		PrintLog(" volumeSplatterVAO is NON-NULL.");
	}
	

}

void Render_SplattingOutput(GLint winWidth_, GLint winHeight_)
{
	// local:
	glm::mat4 ModelViewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, dist));

	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationX), glm::vec3(1.0f, 0.0f, 0.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationY), glm::vec3(0.0f, 1.0f, 0.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationZ), glm::vec3(0.0f, 0.0f, 1.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));

	glm::mat4 TranslationMatrix2 = glm::translate(glm::mat4(1), glm::vec3(-0.5, -0.5, -0.5));


	// code:

	/************* PASS 1: Volume Splatting **************/

	glBindFramebuffer(GL_FRAMEBUFFER, fboID);

	//GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
	//PrintLog("Scene FBO Status = 0x%X\n", status);

	glViewport(0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	//set colour attachment 0 as draw buffer
	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	//clear the color and depth buffer
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_CULL_FACE);
	glUseProgram(shaderProgramObject_Splatting);
	{
		glUniformMatrix4fv(modelViewUniform_Splatting, 1, GL_FALSE, glm::value_ptr(ModelViewMatrix * TranslationMatrix2));
		glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(ModelViewMatrix * TranslationMatrix2)));
		glUniformMatrix3fv(normalMatrixUniform_Splatting, 1, GL_FALSE, glm::value_ptr(normalMatrix));
		glUniformMatrix4fv(projectionMatrixUniform_Splatting, 1, GL_FALSE, glm::value_ptr(perspectiveProjMatrix_glm));

		glBindVertexArray(volumeSplatterVAO);
		glDrawArrays(GL_POINTS, 0, GetTotalVertices());
		glBindVertexArray(0);

	}
	glUseProgram(0);
	glDisable(GL_CULL_FACE);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);


	/************* PASS 2: Gaussian VERTICAL **************/

	glBindFramebuffer(GL_FRAMEBUFFER, filterFBOID);
	glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,blurTexID[0],0);

	glViewport(0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	glDrawBuffer(GL_COLOR_ATTACHMENT0);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgramObject_GaussV);
	{
		glActiveTexture(GL_TEXTURE0);
		glBindTexture(GL_TEXTURE_2D, texID);
		glUniform1i(textureMapGV_Uniform, 0);

		glBindVertexArray(quadVAOID);
		//draw fullscreen quad
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
		glBindVertexArray(0);

	}
	glUseProgram(0);

	
	/************* PASS 3: Gaussian HORIZONTAL **************/

	glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,0,0);
	glDrawBuffer(GL_COLOR_ATTACHMENT1);
	glClear(GL_COLOR_BUFFER_BIT);

	glUseProgram(shaderProgramObject_GaussH);
	{
		glActiveTexture(GL_TEXTURE1);
		glBindTexture(GL_TEXTURE_2D, blurTexID[0]);
		glUniform1i(textureMapGH_Uniform, 1);

		glBindVertexArray(quadVAOID);
		//draw fullscreen quad
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
		glBindVertexArray(0);

	}
	glUseProgram(0);


	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	/************* PASS 4: QUAD **************/


	//reset the default back buffer
	glDrawBuffer(GL_BACK_LEFT);

	glViewport(0, 0, winWidth_, winHeight_);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//reset the default viewport

	glUseProgram(shaderProgramObject_Quad);
	{
		modelViewUniform_Quad = glGetUniformLocation(shaderProgramObject_Quad, "uModelViewMatrix");
		textureMapQuad_Uniform = glGetUniformLocation(shaderProgramObject_Quad, "textureMap");

		glUniformMatrix4fv(modelViewUniform_Quad, 1, GL_FALSE, glm::value_ptr(ModelViewMatrix * TranslationMatrix2));

		glActiveTexture(GL_TEXTURE2);
		glUniform1i(textureMapQuad_Uniform, 2);
		glBindTexture(GL_TEXTURE_2D, blurTexID[1]);

		glBindVertexArray(quadVAOID);
		//draw fullscreen quad to display the final filtered result
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
		glBindVertexArray(0);
	}
	glUseProgram(0);

	glActiveTexture(GL_TEXTURE0);
}


//void Render_SplattingOutput(void)
void Render_SplattingOutput_3(GLint winWidth_,GLint winHeight)
{
	// local:
	glm::mat4 ModelViewMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, dist));

	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationX), glm::vec3(1.0f, 0.0f, 0.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationY), glm::vec3(0.0f, 1.0f, 0.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, glm::radians(rotationZ), glm::vec3(0.0f, 0.0f, 1.0f));
	ModelViewMatrix = glm::rotate(ModelViewMatrix, rotationZ, glm::vec3(0.0f, 0.0f, 1.0f));

	glm::mat4 TranslationMatrix2 = glm::translate(glm::mat4(1), glm::vec3(-0.5, -0.5, -0.5));


	// code:

	glBindFramebuffer(GL_FRAMEBUFFER, fboID);
	glViewport(0, 0, IMAGE_WIDTH, IMAGE_HEIGHT);
	{
		//set colour attachment 0 as draw buffer
		glDrawBuffer(GL_COLOR_ATTACHMENT0);
		//clear the color and depth buffer
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		//set the modelling transform to bring the splatting output to origin
		glm::mat4 TranslationMatrix2 = glm::translate(glm::mat4(1), glm::vec3(-0.5, -0.5, -0.5));

		glEnable(GL_CULL_FACE);
		glUseProgram(shaderProgramObject_Splatting);
		{
			glUniformMatrix4fv(modelViewUniform_Splatting, 1, GL_FALSE, glm::value_ptr(ModelViewMatrix * TranslationMatrix2));
			glm::mat3 normalMatrix = glm::transpose(glm::inverse(glm::mat3(ModelViewMatrix * TranslationMatrix2)));
			glUniformMatrix3fv(normalMatrixUniform_Splatting, 1, GL_FALSE, glm::value_ptr(normalMatrix));
			glUniformMatrix4fv(projectionMatrixUniform_Splatting, 1, GL_FALSE, glm::value_ptr(perspectiveProjMatrix_glm));

			glBindVertexArray(volumeSplatterVAO);
			glDrawArrays(GL_POINTS, 0, GetTotalVertices());
			glBindVertexArray(0);

		}
		glUseProgram(0);
		glDisable(GL_CULL_FACE);

	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);


	//bind the filtering FBO
	glBindFramebuffer(GL_FRAMEBUFFER, filterFBOID);
	{
		//set colour attachment 0 as draw buffer
		glDrawBuffer(GL_COLOR_ATTACHMENT0);

		glUseProgram(shaderProgramObject_GaussV);
		{
			glActiveTexture(GL_TEXTURE0);
			glUniform1i(textureMapGV_Uniform, 0);
			glBindTexture(GL_TEXTURE_2D, texID);

			//glBindTexture(GL_TEXTURE_2D, ####);
			glBindVertexArray(quadVAOID);
			//draw fullscreen quad
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
			glBindVertexArray(0);
		}
		glUseProgram(0);

		//set colour attachment 1 as draw buffer
		glDrawBuffer(GL_COLOR_ATTACHMENT1);
		glUseProgram(shaderProgramObject_GaussH);
		{
			glActiveTexture(GL_TEXTURE1);
			glUniform1i(textureMapGH_Uniform, 1);
			//glBindTexture(GL_TEXTURE_2D, ######);
			glBindTexture(GL_TEXTURE_2D, blurTexID[0]);
			glBindVertexArray(quadVAOID);
			//draw fullscreen quad
			glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
			glBindVertexArray(0);
		}
		glUseProgram(0);

	}
	glBindFramebuffer(GL_FRAMEBUFFER, 0);

	//reset the default back buffer
	glDrawBuffer(GL_BACK_LEFT);
	//reset the default viewport
	glViewport(0, 0, winWidth_, winHeight);

	glUseProgram(shaderProgramObject_Quad);
	{
		modelViewUniform_Quad = glGetUniformLocation(shaderProgramObject_Quad, "uModelViewMatrix");
		textureMapQuad_Uniform = glGetUniformLocation(shaderProgramObject_Quad, "textureMap");

		glUniformMatrix4fv(modelViewUniform_Quad, 1, GL_FALSE, glm::value_ptr(ModelViewMatrix * TranslationMatrix2));
		
		glActiveTexture(GL_TEXTURE2);
		glUniform1i(textureMapQuad_Uniform, 2);
		glBindTexture(GL_TEXTURE_2D, texID);
		//glBindTexture(GL_TEXTURE_2D, blurTexID[1]);

		glBindVertexArray(quadVAOID);
		//draw fullscreen quad to display the final filtered result
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_SHORT, 0);
		glBindVertexArray(0);
	}
	glUseProgram(0);



}


void Update_SplattingOutput(void)
{
	// code:

}

void Uninitialize_Splatting(void)
{
	// code:
	glDeleteBuffers(1, &quadIndicesID);
	glDeleteBuffers(1, &quadVBOID);
	glDeleteVertexArrays(1, &quadVAOID);

	glDeleteRenderbuffers(1, &rboID);
	glDeleteTextures(1, &texID);
	glDeleteFramebuffers(1, &fboID);

	glDeleteTextures(2, blurTexID);
	glDeleteFramebuffers(1, &filterFBOID);


	UninitializeShaders(shaderProgramObject_Quad);
	UninitializeShaders(shaderProgramObject_GaussH);
	UninitializeShaders(shaderProgramObject_GaussV);
	UninitializeShaders(shaderProgramObject_Splatting);

	glDeleteVertexArrays(1, &volumeSplatterVAO);
	glDeleteBuffers(1, &volumeSplatterVBO);

	if (!verticesSplat.empty())
	{
		verticesSplat.clear();
	}

	if (pVolume_Splatting)
	{
		delete[] pVolume_Splatting;
		pVolume_Splatting = NULL;
	}

}


