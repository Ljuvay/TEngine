#include "renderer.h"

namespace Renderer
{
	void ForwardRenderer::init()
	{
		renderQueue.reserve(10); // Just 10 objects for now
	}

	void ForwardRenderer::beginFrame()
	{
		renderQueue.clear();
		glClearColor(clearColor.x, clearColor.y, clearColor.z, 1.0f);
	}

	void ForwardRenderer::submitItem(const renderObject& obj)
	{
		renderQueue.push_back(obj);
	}

	void ForwardRenderer::flush(const glm::vec3& viewPos, const glm::mat4& view, const glm::mat4& proj)
	{
		if(g_window != nullptr)
			glViewport(0, 0, g_window->getWidth(), g_window->getHeight());
		
		for (const auto& obj : renderQueue)
		{
			if (!obj.m_material || !obj.m_mesh) continue;

			glEnable(GL_DEPTH_TEST);
			glEnable(GL_CULL_FACE);
			glDepthMask(GL_TRUE);
			glCullFace(GL_BACK);

			glm::mat4 model(1.0f);

			auto shader = obj.m_material->shader ? obj.m_material->shader : g_assets->getShader("debug");
			if (!shader) continue;
			shader->use();
			shader->setVec3("viewPos", viewPos);
			shader->setMat4("view", view);
			shader->setMat4("model", obj.worldTransform.getWorldTransform());
			shader->setMat4("projection", proj);

			for (auto& uniform : obj.m_uniforms)
			{
				if (!uniform.editable) continue;
				const std::string& name = uniform.name;
				auto& value = uniform.value;

				if (std::holds_alternative<float>(value))
				{
					shader->setFloat(name, std::get<float>(value));
				}
				if (std::holds_alternative<int>(value))
				{
					shader->setInt(name, std::get<int>(value));
				}
				if (std::holds_alternative<bool>(value))
				{
					shader->setBool(name, std::get<bool>(value));
				}
				if (std::holds_alternative<glm::vec2>(value))
				{
					shader->setVec2(name, std::get<glm::vec2>(value));
				}
				if (std::holds_alternative<glm::vec3>(value))
				{
					shader->setVec3(name, std::get<glm::vec3>(value));
				}
				if (std::holds_alternative<glm::vec4>(value))
				{
					shader->setVec4(name, std::get<glm::vec4>(value));
				}
			}

			const auto& textures = obj.m_material->textures;
			bool hasTexture{ false };
			for (GLuint i = 0; i < textures.size(); ++i)
			{
				if (!textures[i]) continue;

				glActiveTexture(GL_TEXTURE0 + i);
				glBindTexture(GL_TEXTURE_2D, textures[i]->tex);
				shader->setInt("texture" + std::to_string(i), static_cast<int>(i));
				hasTexture = true;
			}
			shader->setBool("hasTexture", hasTexture);

			obj.m_mesh->draw();
			GLenum err = glGetError();
			if (err != GL_NO_ERROR)
				std::cout << "GL error: 0x" << std::hex << err << std::dec << "\n";
		}
	}

	void ForwardRenderer::endFrame()
	{

	}

	void ForwardRenderer::setWindowPtr(BackEnd::Window* g_window)
	{
		this->g_window = g_window;
	}

	void ForwardRenderer::setAssetsPtr(BackEnd::AssetManager* g_assets)
	{
		this->g_assets = g_assets;
	}

	void ForwardRenderer::drawMesh()
	{

	}

	void ForwardRenderer::cleanup()
	{
		renderQueue.clear();
	}

} // namespace Renderer