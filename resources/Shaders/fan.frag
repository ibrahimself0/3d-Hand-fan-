#version 330 core

out vec4 FragColor;

in vec3 vWorldPosition;
in vec3 vNormal;
in vec2 vTexCoord;
in vec3 vColor;

uniform sampler2D tex0;
uniform vec3 uCameraPosition;
uniform vec3 uLightPosition;
uniform vec3 uLightColor;
uniform bool uLighting;
uniform bool uTextured;

void main()
{
	vec3 baseColor = uTextured ? texture(tex0, vTexCoord).rgb * vColor : vColor;

	if (!uLighting)
	{
		FragColor = vec4(baseColor, 1.0);
		return;
	}

	vec3 normal = normalize(vNormal);
	if (!gl_FrontFacing)
	{
		normal = -normal;
	}

	vec3 lightDirection = normalize(uLightPosition - vWorldPosition);
	vec3 viewDirection = normalize(uCameraPosition - vWorldPosition);
	vec3 halfVector = normalize(lightDirection + viewDirection);

	float diffuse = max(dot(normal, lightDirection), 0.0);
	float specular = pow(max(dot(normal, halfVector), 0.0), 48.0) * step(0.0, diffuse);
	vec3 ambient = vec3(0.22, 0.25, 0.30) * baseColor;
	vec3 litColor = ambient + uLightColor * (diffuse * baseColor + specular * 0.35);

	FragColor = vec4(litColor, 1.0);
}
