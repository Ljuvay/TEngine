#include "engine/engine.h"

#include "common.h"

namespace
{
	inline constexpr int DEFAULT_MAX_FRAMES_PER_SECOND = 60;
	inline constexpr int DEFAULT_MAX_FRAME_SKIP = 2;
	inline constexpr int DEFAULT_WINDOW_WIDTH = 800;
	inline constexpr int DEFAULT_WINDOW_HEIGHT = 600;

	inline constexpr float FIXED_DT = 1.0f / DEFAULT_MAX_FRAMES_PER_SECOND;
	inline constexpr float MAX_DT = FIXED_DT * static_cast<float>(DEFAULT_MAX_FRAME_SKIP);
}

namespace BackEnd
{
	void Engine::init()
	{
		m_Context.e_Window = std::make_unique<BackEnd::Window>(
			DEFAULT_WINDOW_WIDTH,
			DEFAULT_WINDOW_HEIGHT,
			"TEngine 2027"
		);
		m_Context.e_SceneManager = std::make_unique<Scene::SceneManager>();
		m_Context.e_ForwardRenderer = std::make_unique<Renderer::ForwardRenderer>();
		m_Context.e_Logger = std::make_unique<BackEnd::Logger>();
		m_Context.e_AssetManager = std::make_unique<BackEnd::AssetManager>();
		m_Context.e_SceneEditor = std::make_unique<Scene::SceneEditor>();

		Input::init(m_Context.e_Window.get());

		auto& sceneManager = *m_Context.e_SceneManager;
		auto& renderer = *m_Context.e_ForwardRenderer;
		auto& window = *m_Context.e_Window;
		auto& assetManager = *m_Context.e_AssetManager;
		auto& sceneEditor = *m_Context.e_SceneEditor;
		assetManager.loadAll();
		assetManager.printAll();
		sceneManager.init(assetManager);
		renderer.init();
		renderer.setWindowPtr(&window);
		renderer.setAssetsPtr(&assetManager);
		sceneManager.getCurrentScene()->getCamera().setPerspective(DEFAULT_WINDOW_WIDTH / DEFAULT_WINDOW_HEIGHT);
		sceneEditor.init(&window);
		sceneEditor.setAssets(&assetManager);
		sceneEditor.setSceneManager(&sceneManager);
	}

	void Engine::run()
	{
		auto& window = m_Context.e_Window;
		auto& sceneManager = m_Context.e_SceneManager;
		auto& renderer = m_Context.e_ForwardRenderer;
		auto& sceneEditor = m_Context.e_SceneEditor;

		float lastFrame = glfwGetTime();
		float frameAccumulator{};
		while (!glfwWindowShouldClose(window->getWindow()))
		{
			float currentFrame = glfwGetTime();
			float frameTime = currentFrame - lastFrame;
			lastFrame = currentFrame;
			if (frameTime >= MAX_DT) frameTime = MAX_DT;
			frameAccumulator += frameTime;
			if (frameAccumulator > FIXED_DT * DEFAULT_MAX_FRAMES_PER_SECOND) { frameAccumulator = FIXED_DT * DEFAULT_MAX_FRAMES_PER_SECOND; }

			auto currScene = sceneManager->getCurrentScene();
			auto& sceneCam = currScene->getCamera();

			sceneCam.setPerspective(static_cast<float>(window->getWidth())/static_cast<float>(window->getHeight()));

			window->beginFrame();
			sceneEditor->beginFrame();

			Input::Update();

			while (frameAccumulator >= FIXED_DT) {
				currScene->processInputs(FIXED_DT);

				auto d = window->consumeMouseDelta();
				sceneCam.ProcessMouseMovement(static_cast<float>(d.dx), static_cast<float>(d.dy));
				currScene->update(FIXED_DT);

				frameAccumulator -= FIXED_DT;	
			}

			renderer->beginFrame();
			sceneEditor->displayEngine(1.0f / frameTime, frameTime);
			sceneEditor->displayScene();
			currScene->upload(renderer.get());
			renderer->flush(sceneCam.Position, sceneCam.GetViewMatrix(), sceneCam.getProjection());
			renderer->endFrame();
			sceneEditor->endFrame();


			window->endFrame();
			if (Input::KeyPressed(GLFW_KEY_ESCAPE))
			{
				glfwSetWindowShouldClose(window->getWindow(), true);
			}
			if (Input::KeyPressed(GLFW_KEY_BACKSPACE))
			{
				window->toggleCaptured();
			}
		}
	}

	void Engine::cleanup()
	{
		m_Context.e_SceneManager.reset();
		m_Context.e_ForwardRenderer.reset();
		m_Context.e_AssetManager.reset();
		m_Context.e_Window.reset();
		m_Context.e_Logger.reset();
	}
}