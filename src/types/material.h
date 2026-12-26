#ifndef MATERIAL_H
#define MATERIAL_H

#include <memory>
#include <string>
#include <vector>
#include <utility>

#include "texture.h"
#include "shader/shader.h"
#include "types/uniform.h"

struct Material
{
	Material() {
		textures.reserve(8);
	}
	~Material() {};

	std::string identifier{};
	std::shared_ptr<Shader> shader;
	std::vector<std::shared_ptr<Texture>> textures;
	std::vector<Uniform> uniforms;

	void setShader(std::shared_ptr<Shader> newShader)
	{
		shader = std::move(newShader);
		uniforms.clear();
		if (shader) {
			uniforms = shader->getUniforms();
		}
	}

	void setUniform(const std::string& name, UniformValue value)
	{
		for (auto& uniform : uniforms)
		{
			if (uniform.name == name)
			{
				uniform.value = std::move(value);
				return;
			}
		}
	}

	void setTexture(size_t index, std::shared_ptr<Texture> texture)
	{
		if (textures.size() <= index) textures.resize(index + 1);
		textures[index] = std::move(texture);
	}
};

#endif // !MATERIAL_H
