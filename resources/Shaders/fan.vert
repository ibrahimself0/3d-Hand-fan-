#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTex;
layout (location = 3) in vec3 aColor;

uniform mat4 uModel;
uniform mat4 uView;
uniform mat4 uProjection;

out vec3 vWorldPosition;
out vec3 vNormal;
out vec2 vTexCoord;
out vec3 vColor;

void main()
{
	vec4 worldPosition = uModel * vec4(aPos, 1.0);
	vWorldPosition = worldPosition.xyz;
	vNormal = normalize(mat3(uModel) * aNormal);
	vTexCoord = aTex;
	vColor = aColor;
	gl_Position = uProjection * uView * worldPosition;
}
