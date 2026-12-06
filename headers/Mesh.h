#ifndef MESH_CLASS_H
#define MESH_CLASS_H

#include<vector>
#include<glad/glad.h>
#include"VAO.h"
#include"VBO.h"
#include"EBO.h"
#include"Vertex.h"

class Mesh
{
public:
	Mesh();
	Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, GLenum usage = GL_STATIC_DRAW);

	void SetData(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, GLenum usage = GL_STATIC_DRAW);
	void UpdateVertices(const std::vector<Vertex>& vertices);
	void Draw();
	void Delete();

private:
	VAO vao;
	VBO vbo;
	EBO ebo;
	GLsizei indexCount;
};

#endif
