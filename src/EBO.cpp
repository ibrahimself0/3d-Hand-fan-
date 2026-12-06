#include"EBO.h"


EBO::EBO()
{
	glGenBuffers(1, &ID);
}

EBO::EBO(GLuint* indices, GLsizeiptr size, GLenum usage)
{
	glGenBuffers(1, &ID);
	SetData(indices, size, usage);
}


void EBO::SetData(GLuint* indices, GLsizeiptr size, GLenum usage)
{
	Bind();
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, indices, usage);
}


void EBO::Bind()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ID);
}


void EBO::Unbind()
{
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}


void EBO::Delete()
{
	glDeleteBuffers(1, &ID);
}
