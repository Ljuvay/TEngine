#ifndef GPUMESH_H
#define GPUMESH_H

#include <utility>
#include <cstdint>

#include "common.h"
#include "mesh.h"

struct GPUMesh
{
	GLuint VAO = 0;
	GLuint VBO = 0;
	GLuint EBO = 0; 
	GLuint indexCount = 0;
	GLenum usage = GL_STATIC_DRAW;

	GPUMesh() = default;
	~GPUMesh() { destroy(); }

	GPUMesh(const GPUMesh&) = delete;
	GPUMesh& operator=(const GPUMesh&) = delete;

	GPUMesh(GPUMesh&& o) noexcept
		: VAO(o.VAO), VBO(o.VBO), EBO(o.EBO),
		indexCount(o.indexCount), usage(o.usage)
	{
		o.VAO = o.VBO = o.EBO = 0;
		o.indexCount = 0;
	}

	GPUMesh& operator=(GPUMesh&& o) noexcept
	{
		if (this != &o)
		{
			destroy();
			VAO = o.VAO; VBO = o.VBO; EBO = o.EBO;
			indexCount = o.indexCount; usage = o.usage;
			o.VAO = o.VBO = o.EBO = 0;
			o.indexCount = 0;
		}
		return *this;
	}

	void upload(const Mesh& m)
	{
		destroy();

		glGenVertexArrays(1, &VAO);
		glBindVertexArray(VAO);

		glGenBuffers(1, &VBO);
		glBindBuffer(GL_ARRAY_BUFFER, VBO);
		glBufferData(GL_ARRAY_BUFFER, m.vertices.size() * sizeof(Vertex),
			m.vertices.data(), usage);

		glGenBuffers(1, &EBO);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, m.indices.size() * sizeof(uint32_t),
			m.indices.data(), usage);

		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, position));
		glEnableVertexAttribArray(0);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, normal));
		glEnableVertexAttribArray(1);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, uv));
		glEnableVertexAttribArray(2);
		glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, tangent));
		glEnableVertexAttribArray(3);

		indexCount = static_cast<GLsizei>(m.indices.size());

		glBindBuffer(GL_ARRAY_BUFFER, 0);
		glBindVertexArray(0);
	}

	void draw() const
	{
		glBindVertexArray(VAO);
		glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);
	}

	void destroy()
	{
		if (VBO) { glDeleteBuffers(1, &VBO); }
		if (EBO) { glDeleteBuffers(1, &EBO); }
		if (VAO) { glDeleteVertexArrays(1, &VAO); }
		VBO = 0, EBO = 0, VAO = 0, indexCount = 0;
	}
};

#endif // !GPUMESH_H
