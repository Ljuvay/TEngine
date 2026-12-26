#ifndef RENDERER_H
#define RENDERER_H

#include "common.h"

#include <vector>
#include <memory>
#include <string>

#include "window/window.h"
#include "shader/shader.h"
#include "types/cTypes.h"
#include "assetManager/assetManager.h"

inline constexpr glm::vec3 DEFAULT_CLEAR_COLOR(0.2, 0.2, 0.7);

namespace Renderer
{

	struct renderObject
	{
		const GPUMesh* m_mesh;
		const Material* m_material;
		std::vector<Uniform> m_uniforms;
		Transform worldTransform;
	};

	class ForwardRenderer
	{
	public:
		ForwardRenderer() = default;
		~ForwardRenderer() { cleanup(); }

		ForwardRenderer(const ForwardRenderer&) = delete;
		ForwardRenderer& operator=(const ForwardRenderer&) = delete;
		ForwardRenderer(ForwardRenderer&& e) = delete;

		void init();

		void beginFrame();
		void submitItem(const renderObject& obj);
		void flush(const glm::vec3& viewPos, const glm::mat4& view, const glm::mat4& proj);
		void endFrame();

		void setWindowPtr(BackEnd::Window* g_window);
		void setAssetsPtr(BackEnd::AssetManager* g_assets);

		void drawMesh();

		void cleanup();

		glm::vec3 clearColor = DEFAULT_CLEAR_COLOR;

	private:
		std::vector<renderObject> renderQueue;
		BackEnd::Window* g_window = nullptr;
		BackEnd::AssetManager* g_assets = nullptr;
	};
}

#endif // !RENDERER_H