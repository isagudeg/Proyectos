#version 330 core

in vec3 ourNormal;
in vec3 FragPos;
in vec3 ourColor;
in vec2 TexCoord;

out vec4 FragColor;

uniform vec3 viewPos;
uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 objectColor;
uniform vec3 lightDir;

uniform sampler2D ourTexture;
uniform bool luzActiva;

void main()

{	

	// ambiente
	float ambientI = 0.5;
	vec3 ambient = ambientI * lightColor;

	vec3 ld = normalize(-lightPos);
	ld=lightDir;

	vec3 fd = normalize(vec3((FragPos - lightPos)));

	if(acos(dot(fd,ld)) <radians(15.0)) {
		//difusa
		vec3 norm = normalize(ourNormal);
		vec3 lightDir = normalize(lightPos - FragPos);
		float diff = max(dot(norm, lightDir), 0.0);
		vec3 diffuse = diff * lightColor;

		// especular
		float specularStrength = 1.0;
		vec3 viewDir = normalize(viewPos - FragPos);
		vec3 reflectDir = reflect(-lightDir, norm);
		float spec = pow(max(dot(viewDir, reflectDir), 0.0), 128);
		vec3 specular = specularStrength * spec * lightColor;

		//Resultado
		vec3 result = (ambient + diffuse + specular) * ourColor;

		vec4 textColor = texture(ourTexture, TexCoord);

		if(luzActiva){
			if(textColor.a < 0.1) discard;
			else FragColor = mix (vec4(result, 1.0), textColor, .5);
		}
		else {
			if (textColor.a < 0.1) discard;
			else FragColor = textColor;
		}


	}
	else{
		vec3 result = (ambient) * ourColor;
		vec4 textColor = texture(ourTexture, TexCoord);

		if(luzActiva){
			if(textColor.a < 0.1) discard;
			else FragColor = mix (vec4(result, 1.0), textColor, .2);
		}
		else {
			if (textColor.a < 0.1) discard;
			else FragColor = textColor;
		}
	}
}


