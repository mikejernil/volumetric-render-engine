

#version 460 core

smooth in vec3 oTexCoords;
uniform sampler3D u_Volume3DSampler;
uniform vec4 u_Color; //constant colour to multiply the volume density with	it // 28August2024: VVG: HalfSlicing Light :

out vec4 FragColor;		
void main(void)
{             
	FragColor = texture(u_Volume3DSampler, oTexCoords).rrrr * u_Color;
}

