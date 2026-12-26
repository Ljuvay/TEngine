#ifndef ENGINE_H
#define ENGINE_H

#include <memory>

#include "common.h"
#include "window/window.h"
#include "scene/sceneManager.h"
#include "scene/sceneEditor.h"
#include "input/input.h"
#include "renderer/renderer.h"
#include "assetManager/assetManager.h"
#include "camera/camera.h"
#include "scene/scene.h"
#include "logging/logging.h"

namespace BackEnd
{
	struct EngineContext
	{
		std::unique_ptr<BackEnd::Window> e_Window;
		std::unique_ptr<Scene::SceneManager> e_SceneManager;
		std::unique_ptr<Renderer::ForwardRenderer> e_ForwardRenderer;
		std::unique_ptr<BackEnd::Logger> e_Logger;
		std::unique_ptr<BackEnd::AssetManager> e_AssetManager;
		std::unique_ptr<Scene::SceneEditor> e_SceneEditor;
	};

	class Engine
	{
	public:
		Engine() = default;
		~Engine() { cleanup(); }

		Engine(const Engine&) = delete;
		Engine& operator=(const Engine&) = delete;
		Engine(Engine&& e) = delete;

		void init();
		void run();
		void cleanup();

		EngineContext& getContext() { return m_Context; }
		const EngineContext& getContext() const { return m_Context; }
	private:
		EngineContext m_Context;
	};
} // namespace BackEnd

#endif // !ENGINE_H