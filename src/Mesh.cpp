#include"Mesh.h"
#include<cstddef>

Mesh::Mesh()
{
	indexCount = 0;
}

Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, GLenum usage)
{
	indexCount = 0;
	SetData(vertices, indices, usage);
}

void Mesh::SetData(const std::vector<Vertex>& vertices, const std::vector<GLuint>& indices, GLenum usage)
{
	vao.Bind();
	vbo.SetData(reinterpret_cast<GLfloat*>(const_cast<Vertex*>(vertices.data())),
		static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)), usage);
	ebo.SetData(const_cast<GLuint*>(indices.data()),
		static_cast<GLsizeiptr>(indices.size() * sizeof(GLuint)));

	GLsizeiptr stride = sizeof(Vertex);
	vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, stride, reinterpret_cast<void*>(offsetof(Vertex, position)));
	vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, stride, reinterpret_cast<void*>(offsetof(Vertex, normal)));
	vao.LinkAttrib(vbo, 2, 2, GL_FLOAT, stride, reinterpret_cast<void*>(offsetof(Vertex, texCoord)));
	vao.LinkAttrib(vbo, 3, 3, GL_FLOAT, stride, reinterpret_cast<void*>(offsetof(Vertex, color)));
	vao.Unbind();
	vbo.Unbind();
	ebo.Unbind();

	indexCount = static_cast<GLsizei>(indices.size());
}

void Mesh::UpdateVertices(const std::vector<Vertex>& vertices)
{
	vbo.Update(reinterpret_cast<GLfloat*>(const_cast<Vertex*>(vertices.data())),
		static_cast<GLsizeiptr>(vertices.size() * sizeof(Vertex)));
}

void Mesh::Draw()
{
	vao.Bind();
	glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
	vao.Unbind();
}

void Mesh::Delete()
{
	vao.Delete();
	vbo.Delete();
	ebo.Delete();
	indexCount = 0;
}
