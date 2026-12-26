#ifndef MODEL_H
#define MODEL_H

#include <memory>

#include "gpuMesh.h"
#include "material.h"

struct Model
{
	Model() = default;
	~Model() = default;

	//Model(const Model&) = delete;
	//Model& operator=(const Model&) = delete;

	//Model(Model&& other) noexcept = default;
	//Model& operator=(Model&& other) noexcept = default;

	std::shared_ptr<GPUMesh> gpuPtr{};
	std::shared_ptr<Material> matPtr{};
};

#endif // !MODEL_H
