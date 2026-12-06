#include"VBO.h"


VBO::VBO()
{
	glGenBuffers(1, &ID);
}

VBO::VBO(GLfloat* vertices, GLsizeiptr size, GLenum usage)
{
	glGenBuffers(1, &ID);
	SetData(vertices, size, usage);
}


void VBO::SetData(GLfloat* vertices, GLsizeiptr size, GLenum usage)
{
	Bind();
	glBufferData(GL_ARRAY_BUFFER, size, vertices, usage);
}


void VBO::Update(GLfloat* vertices, GLsizeiptr size)
{
	Bind();
	glBufferSubData(GL_ARRAY_BUFFER, 0, size, vertices);
}


void VBO::Bind()
{
	glBindBuffer(GL_ARRAY_BUFFER, ID);
}


void VBO::Unbind()
{
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}


void VBO::Delete()
{
	glDeleteBuffers(1, &ID);
}
