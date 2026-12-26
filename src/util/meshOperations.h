#ifndef MESHOPERATIONS_H
#define MESHOPERATIONS_H

#include <vector>
#include <cmath>

#include "common.h"
#include "types/cTypes.h"

namespace Util {
	inline void computeTangents(Mesh& m)
	{
		std::vector<glm::vec3> tan(m.vertices.size(), glm::vec3(0.0f));
		std::vector<glm::vec3> bit(m.vertices.size(), glm::vec3(0.0f));

		for (size_t i = 0; i + 2 < m.indices.size(); i += 3)
		{
			const unsigned int i0 = m.indices[i];
			const unsigned int i1 = m.indices[i + 1];
			const unsigned int i2 = m.indices[i + 2];

			glm::vec3 p0 = m.vertices[i0].position;
			glm::vec3 p1 = m.vertices[i1].position;
			glm::vec3 p2 = m.vertices[i2].position;

			glm::vec3 edge1 = p1 - p0;
			glm::vec3 edge2 = p2 - p0;

			glm::vec2 uv0 = m.vertices[i0].uv;
			glm::vec2 uv1 = m.vertices[i1].uv;
			glm::vec2 uv2 = m.vertices[i2].uv;

			glm::vec2 duv1 = uv1 - uv0;
			glm::vec2 duv2 = uv2 - uv0;

			float det = (duv1.x * duv2.y - duv2.x * duv1.y);
			if (std::fabs(det) < 1e-8f) continue;
			float f = 1.0f / det;

			glm::vec3 t = (edge1 * duv2.y - edge2 * duv1.y) * f;
			glm::vec3 b = (edge2 * duv1.x - edge1 * duv2.x) * f;

			tan[i0] += t; tan[i1] += t; tan[i2] += t;
			bit[i0] += b; bit[i1] += b; bit[i2] += b;
		}
		for (size_t i = 0; i < m.vertices.size(); ++i)
		{
			glm::vec3 n = m.vertices[i].normal;
			glm::vec3 t = tan[i] - n * glm::dot(n, tan[i]);

			if (glm::dot(t, t) < 1e-8f)
			{
				m.vertices[i].tangent = glm::vec4(1.0f, 0.0f, 0.0f, 1.0f);
				continue;
			}
			t = glm::normalize(t);
			float w = glm::dot(glm::cross(n, t), bit[i]) < 0.0f ? -1.0f : 1.0f;
			m.vertices[i].tangent = glm::vec4(t, w);
		}
	}
} // !namespace Util

#endif // !MESHOPERATIONS_H
