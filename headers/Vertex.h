#ifndef VERTEX_CLASS_H
#define VERTEX_CLASS_H

#include<glm/glm.hpp>

struct Vertex
{
	glm::vec3 position;
	glm::vec3 normal;
	glm::vec2 texCoord;
	glm::vec3 color;
};

#endif
