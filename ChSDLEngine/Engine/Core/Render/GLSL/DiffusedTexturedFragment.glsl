#version 330 core
out vec4 FragColor;

in vec2 TexCoord;

in vec3 Normal;
in vec3 FragPos;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 objectColor;

uniform sampler2D texture1;
uniform sampler2D texture2;

void main()
{
	float ambientFoton = 0.05;
	vec3 ambient = ambientFoton * lightColor;

	vec3 norm = normalize(Normal);
	vec3 DirLight = normalize(lightPos - FragPos);
	float diff = max(dot(norm, DirLight), 0.0);
	vec3 diffuse = diff * lightColor;
	
	vec4 TextureMix = mix(texture(texture1, TexCoord), texture(texture2, TexCoord), 0.8);
	
	vec3 result = (ambient + diffuse) * objectColor;
	
	FragColor = TextureMix * vec4(result, 1.0) ;
}