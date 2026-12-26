#include "assetManager.h"
#include "util/objparser.h"
#include "util/meshOperations.h"

namespace BackEnd
{
	std::shared_ptr<GPUMesh> AssetManager::getMesh(const std::string& name)
	{
		auto it = m_meshes.find(name);
		if (it == m_meshes.end())
		{
			std::cerr << "[ASSETS] Unknown mesh: " << name << std::endl;
			return nullptr;
		}
		return it->second;
	}

	std::shared_ptr<Shader> AssetManager::getShader(const std::string& name)
	{
		auto it = m_shaders.find(name);
		if (it == m_shaders.end())
		{
			std::cerr << "[ASSETS] Unknown shader: " << name << std::endl;
			return nullptr;
		}
		return it->second;
	}

	std::shared_ptr<Texture> AssetManager::getTexture(const std::string& name)
	{
		auto it = m_textures.find(name);
		if (it == m_textures.end())
		{
			std::cerr << "[ASSETS] Unknown texture: " << name << std::endl;
			return nullptr;
		}
		return it->second;
	}

	void AssetManager::loadAll()
	{
		const std::filesystem::path meshDir = std::filesystem::path(RES_DIR) / "meshes";
		const std::filesystem::path shaderDir = std::filesystem::path(RES_DIR) / "shaders";
		const std::filesystem::path textureDir = std::filesystem::path(RES_DIR) / "textures";

		if (std::filesystem::exists(meshDir))
			for (const auto& e : std::filesystem::directory_iterator(meshDir))
				if (e.is_regular_file() && e.path().extension() == ".obj")
					loadMesh(e.path().stem().string(), e.path());

		if(std::filesystem::exists(shaderDir))
			for (const auto& e : std::filesystem::directory_iterator(shaderDir))
			{
				const std::string file = e.path().filename().string();
				if (!e.is_regular_file() || !file.ends_with(".vert.glsl")) continue;

				const std::string name = file.substr(0, file.size() - 10);
				const std::filesystem::path frag = e.path().parent_path() / (name + ".frag.glsl");

				if (std::filesystem::exists(frag))
					loadShader(name, e.path(), frag);
				else
					std::cerr << "[ASSETS] Missing fragment shader for " << file << std::endl;
			}

		if (std::filesystem::exists(textureDir))
			for (const auto& e : std::filesystem::directory_iterator(textureDir))
			{
				const std::string file = e.path().filename().string();
				if (e.is_regular_file() && (e.path().extension() == ".png" || e.path().extension() == ".jpg"))
					loadTexture(e.path().stem().string(), e.path());
			}
	}

	void AssetManager::printAll()
	{
		for (auto it = m_meshes.begin(); it != m_meshes.end(); ++it)
		{
			std::cout << it->first << std::endl;
		}
		for (auto it = m_shaders.begin(); it != m_shaders.end(); ++it)
		{
			std::cout << it->first << std::endl;
		}
		for (auto it = m_textures.begin(); it != m_textures.end(); ++it)
		{
			std::cout << it->first << std::endl;
		}
	}

	std::shared_ptr<GPUMesh> AssetManager::loadMesh(const std::string& name, const std::filesystem::path& path)
	{
		if (m_meshes.contains(name))
		{
			std::cerr << "[ASSETS] Duplicate mesh name: " << name << std::endl;
			return m_meshes[name];
		}

		Mesh cpu = Util::loadObj(path.string());
		if (cpu.vertices.empty())
		{
			std::cerr << "[ASSETS] Failed to load mesh : " << path << std::endl;
			return nullptr;
		}

		Util::computeTangents(cpu);
		auto gpu = std::make_shared<GPUMesh>();
		gpu->upload(cpu);
		m_meshes[name] = gpu;
		return gpu;
	}

	std::shared_ptr<Shader> AssetManager::loadShader(const std::string& name, const std::filesystem::path& vert, const std::filesystem::path& frag)
	{
		if (m_shaders.contains(name))
		{
			std::cerr << "[ASSETS] Duplicate shader name: " << name << std::endl;
			return m_shaders[name];
		}

		auto shader = std::make_shared<Shader>(vert.string(), frag.string());
		m_shaders[name] = shader;
		return shader;
	}

	std::shared_ptr<Texture> AssetManager::loadTexture(const std::string& name, const std::filesystem::path& path)
	{
		if (m_textures.contains(name))
		{
			std::cerr << "[ASSETS] Duplicate texture name: " << name << std::endl;
			return m_textures[name];
		}

		auto texture = std::make_shared<Texture>();
		texture->upload(path.string());
		m_textures[name] = texture;
		return texture;
	}

}