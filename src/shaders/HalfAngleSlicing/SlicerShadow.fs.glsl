//SlicerShadow.fs


#version 460 core

smooth in vec3 oTexCoords;
smooth in vec4 oShadowTexSampling_TexCoords; // INPUT: interpolated shadow texture sampling coordinates

uniform sampler3D u_Volume3DSampler;
uniform sampler2D u_ShadowTextureSampler;
uniform vec4 u_Color;	

out vec4 FragColor;		
void main(void)
{             
	
	// get the light intensity from the shadow texture
	 vec3 lightIntensity =  textureProj(u_ShadowTextureSampler, oShadowTexSampling_TexCoords.xyw).xyz;

	//get the volume density from the volume dataset
	float fVolumeDensity = texture(u_Volume3DSampler,oTexCoords).r;

	//remove low density values to remove artefacts
	if(fVolumeDensity > 0.1)
	{
			//get alpha from the volume density
			float alpha = clamp(fVolumeDensity, 0.0, 1.0);

			//multiply the alpha with the alpha of the colour
			alpha *= u_Color.a;

			//return the final colour by multiplying the colour with 
			//light intensity and alpha
			FragColor = vec4(u_Color.xyz * lightIntensity*alpha, alpha);

			//FragColor = vec4(1.0,0.0,0.0,1.0); // DEBUG
	}
}

