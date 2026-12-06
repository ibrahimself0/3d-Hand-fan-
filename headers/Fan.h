#ifndef FAN_CLASS_H
#define FAN_CLASS_H

#include<vector>
#include<glad/glad.h>
#include<glm/glm.hpp>
#include"Mesh.h"
#include"Vertex.h"

class FanShader;

class Fan
{
public:
	static constexpr int RibCount = 13;
	static constexpr float MaxOpening = 150.0f;
	static constexpr float MinOpening = 6.0f;

	Fan();

	static float RibAngle(int index, float openingAngle);

	void Render(FanShader& shader, const glm::mat4& view, const glm::mat4& projection,
		const glm::mat4& root, float openingAngle);
	void Delete();

private:
	static constexpr int RadialSegments = 12;
	static constexpr int WidthSegments = 3;
	static constexpr float InnerRadius = 0.16f;
	static constexpr float OuterRadius = 2.42f;

	Mesh ribMesh;
	Mesh handleMesh;
	Mesh pivotMesh;
	std::vector<Mesh> panelMeshes;
	std::vector<std::vector<Vertex>> panelVertices;
	std::vector<GLuint> panelIndices;
	float lastOpeningAngle;

	void UpdatePanels(float openingAngle);
	static void RecalculateNormals(std::vector<Vertex>& vertices);
};

#endif
