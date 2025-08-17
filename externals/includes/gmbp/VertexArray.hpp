#pragma once

#include <glm/glm.hpp>

#include <vector>

#include "Shader.hpp"
#include "Typedefs.hpp"
#include "Vertex.hpp"

namespace gmbp
{
	class VertexArray
	{
	public:
		void appendVertex(Vertex vertex);
		void appendArray(std::vector<Vertex> vertices);
		void draw(Shader shader);

		void updateBuffer();
		void reserve(u64 capacity);
		void clear();
		const u64 length() const;

		void bind();

		VertexArray(GLenum drawMode, GLint drawUsage);
		~VertexArray();

		Vertex& operator[](u32 index);
		const Vertex& operator[](u32 index) const;

	private:
		std::vector<Vertex> m_vertices;

		GLenum m_drawMode = 0;
		GLint m_drawUsage = 0;
		u32 m_vao = 0;
		u32 m_vbo = 0;
	};
}