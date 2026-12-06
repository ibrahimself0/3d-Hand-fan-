#ifndef EBO_CLASS_H
#define EBO_CLASS_H

#include<glad/glad.h>

class EBO
{
public:
	// ID reference of Elements Buffer Object
	GLuint ID;
	// Constructor that generates a Elements Buffer Object and links it to indices
	EBO();
	EBO(GLuint* indices, GLsizeiptr size, GLenum usage = GL_STATIC_DRAW);

	// Uploads or replaces the index data
	void SetData(GLuint* indices, GLsizeiptr size, GLenum usage = GL_STATIC_DRAW);
	// Binds the EBO
	void Bind();
	// Unbinds the EBO
	void Unbind();
	// Deletes the EBO
	void Delete();
};

#endif
