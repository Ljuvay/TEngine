#ifndef UNIFORM_H
#define UNIFORM_H

#include <string>
#include <variant>

#include "common.h"

struct Texture;

using UniformValue = std::variant<
	float,
	int,
	bool,
	glm::vec2,
	glm::vec3,
	glm::vec4,
	Texture*
>;

struct Uniform
{
	std::string name;
	UniformValue value;
	bool editable = true;
};

#endif // !UNIFORM_H
