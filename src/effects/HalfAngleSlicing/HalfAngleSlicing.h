#pragma once

#include "../../utils/common.h"
#include "../../utils/OpenGL/GLShaders.h"




// global variables :

extern GLuint shaderProgramObject_TextureSlicer;
extern GLuint shaderProgramObject_SlicerShadow;
extern GLuint shaderProgramObject_Flat;
extern GLuint shaderProgramObject_Quad;

// function prototypes:

void Initialize_HalfAngleSlicing(void);



void LoadShaders_TextureSlicer(void);
void LoadShaders_Slicer_Shadow(void);
void LoadShaders_Flat(void);
void LoadShaders_Quad(void);
void setup_VAO_VBO_data(void);
void setup_FBO_data(void);

void Uninitialize_HalfAngleSlicing(void);


