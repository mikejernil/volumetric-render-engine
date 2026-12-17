//Quad.fs


#version 460 core

smooth in vec2 oTexCoords; //interpolated varying from the vertex shader

uniform sampler2D u_TextureMap; //texture Sampler

out vec4 FragColor;		
void main(void)
{             

	FragColor = texture(u_TextureMap, oTexCoords);  //sample the texture map at the given texture coordinate
	
	// FragColor = vec4(1.0,0.5,0.0,1.0);  // DEBUG

}

