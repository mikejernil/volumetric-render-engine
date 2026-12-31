#pragma once

#include "../../utils/common.h"
#include "../../utils/OpenGL/GLShaders.h"


// variable declarations:
extern GLuint shaderProgramObject_Splatting;
extern GLuint modelViewUniform_Splatting;
extern GLuint projectionMatrixUniform_Splatting;
extern GLuint normalMatrixUniform_Splatting;
extern GLuint splatSizeUniform_Splatting;

extern int XDIM_Splatting;
extern int YDIM_Splatting;
extern int ZDIM_Splatting;

extern GLubyte* pVolume_Splatting;
extern glm::vec3 invDim_Splat;

extern GLubyte isoValue_Splat;

extern int X_SAMPLING_DST;
extern int Y_SAMPLING_DST;
extern int Z_SAMPLING_DST;

extern GLuint volumeSplatterVBO;
extern GLuint volumeSplatterVAO;

struct Vertex_Splat
{
	glm::vec3 pos, normal;
};
extern std::vector<Vertex_Splat> verticesSplat;

extern glm::vec3 scaleValues;


extern GLuint shaderProgramObject_GaussH;
extern GLuint shaderProgramObject_GaussV;
extern GLuint shaderProgramObject_Quad;

extern GLuint textureMapGH_Uniform;
extern GLuint textureMapGV_Uniform;

extern GLuint modelViewUniform_Quad;
extern GLuint textureMapQuad_Uniform;

//filter FBO and normal FBO and renderbuffer IDs
extern GLuint filterFBOID, fboID, rboID;

//blur texture IDs
extern GLuint blurTexID[2];
//colour attachment texture ID
extern GLuint texID;

//quad vertex array and vertex buffer object IDs
extern GLuint quadVAOID;
extern GLuint quadVBOID;
extern GLuint quadIndicesID;

extern int WIDTH;
extern int HEIGHT;

//number of times to down sample
extern int DOWN_SAMPLE;
//down sampled image size
extern int IMAGE_WIDTH;
extern int IMAGE_HEIGHT;


// function declarations:

int Initialize_Splatting(void);
void SetupSplatting(int XDIM_, int YDIM_, int ZDIM_);
void LoadVolume(const std::string volume_data_);
void SetIsosurfaceValue_forSplatting(const GLubyte value);
void SetNumSamplingVoxels_forSplat(const int x, const int y, const int z);
void SampleVoxel(const int x, const int y, const int z);
GLubyte SampleVolume(const int x, const int y, const int z);
glm::vec3 GetNormal(const int x, const int y, const int z);
void SplatVolume(void);
size_t GetTotalVertices();

void Initialize_Splatting_Geometry(void);
void Render_SplattingOutput(GLint , GLint );
void Update_SplattingOutput(void);
void Uninitialize_Splatting(void);



