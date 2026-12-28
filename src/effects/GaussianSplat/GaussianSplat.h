#pragma once

#include "../../utils/common.h"
#include "../../utils/OpenGL/GLShaders.h"


// variable declarations:
extern GLuint shaderProgramObject_Splatting;
extern GLuint modelViewProjectionUniform_Splatting;
extern GLuint textureVolumeUniform_Splatting;


// function declarations:

int Initialize_Splatting(void);
void Initialize_Splatting_Geometry(void);
void Render_SplattingOutput(void);
void Update_SplattingOutput(void);
void Uninitialize_Splatting(void);



