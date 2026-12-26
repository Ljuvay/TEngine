#ifndef ASSETMANAGER_H
#define ASSETMANAGER_H

#include <stb_image.h>

#include <iostream>
#include <filesystem>
#include <string>
#include <memory>
#include <unordered_map>

#include "common.h"
#include "types/material.h"
#include "types/texture.h"
#include "types/gpuMesh.h"
#include "shader/shader.h"

namespace BackEnd
{
	namespace
	{
		template<typename T>
		using Cache = std::unordered_map<std::string, std::shared_ptr<T>>;
	}

	class AssetManager
	{
	public:
		std::shared_ptr<GPUMesh> getMesh(const std::string& name);
		std::shared_ptr<Shader> getShader(const std::string& name);
		std::shared_ptr<Texture> getTexture(const std::string& name);

		const Cache<Shader>& getShaders() const { return m_shaders; }
		const Cache<Texture>& getTextures() const { return m_textures; }

		void loadAll();
		void printAll();
	private:
		std::shared_ptr<GPUMesh> loadMesh(const std::string& name,
			const std::filesystem::path& path);
		std::shared_ptr<Shader> loadShader(const std::string& name,
			const std::filesystem::path& vert,
			const std::filesystem::path& frag);
		std::shared_ptr<Texture> loadTexture(const std::string& name,
			const std::filesystem::path& path);

		Cache<GPUMesh> m_meshes;
		Cache<Shader> m_shaders;
		Cache<Texture> m_textures;
	};
}

#endif // !ASSETMANAGER_H
