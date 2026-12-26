#ifndef MESH_H
#define MESH_H

#include <glm/glm.hpp>

#include <vector>
#include <string>

#include "vertex.h"

struct Mesh
{
	std::string name{""};
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
};

#endif // !MESH_H
