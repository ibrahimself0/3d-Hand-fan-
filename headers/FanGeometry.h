#ifndef FAN_GEOMETRY_CLASS_H
#define FAN_GEOMETRY_CLASS_H

#include<vector>
#include<functional>
#include<glad/glad.h>
#include<glm/glm.hpp>
#include"Vertex.h"

struct GeometryData
{
	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;
};

class FanGeometry
{
public:
	static GeometryData Rod(float yStart, float yEnd,
		const std::function<float(float)>& radiusX,
		const std::function<float(float)>& radiusZ,
		const glm::vec3& color, int lengthSegments = 12, int sides = 10);

	static GeometryData CylinderZ(float radius, float halfLength, float centerZ,
		const glm::vec3& color, int sides = 24);

	static GeometryData Combine(const std::vector<GeometryData>& parts);

	static GeometryData PanelGrid(int radialSegments, int widthSegments,
		const glm::vec3& color);
};

#endif
