#include "Turbulent.h"

namespace Scene {

	Turbulent::Turbulent(BackEnd::AssetManager& aM) : SceneBase(aM)
	{
		m_camera.Position = glm::vec3(0.0, 10.0, 10.0);
		m_camera.pitch = -45.0;

		auto groundPlane = std::make_shared<Model>();
		groundPlane->gpuPtr = m_assets->getMesh("billboard");
		groundPlane->matPtr = std::make_shared<Material>();
		groundPlane->matPtr->setShader(m_assets->getShader("debug"));

		sceneModel groundModel;
		groundModel.alias = "Ground Plane";
		groundModel.ptrModel = groundPlane;
		groundModel.mTransform.scale = glm::vec3(25.0f);
		groundModel.mTransform.rotation.x = 90.0f;

		m_models.push_back(groundModel);
	}

	void Turbulent::processInputs(const float dt)
	{
		if (Input::KeyDown(GLFW_KEY_W))
		{
			m_camera.ProcessInputs(FORWARD, dt);
		}
		if (Input::KeyDown(GLFW_KEY_S))
		{
			m_camera.ProcessInputs(BACKWARD, dt);
		}
		if (Input::KeyDown(GLFW_KEY_A))
		{
			m_camera.ProcessInputs(LEFT, dt);
		}
		if (Input::KeyDown(GLFW_KEY_D))
		{
			m_camera.ProcessInputs(RIGHT, dt);
		}
	}

	void Turbulent::update(const float dt)
	{
		const float Ground_Height = 0.0f;
		const float Head_Height = 3.0f;
		while (m_camera.Position.y > Ground_Height + Head_Height)
		{
			m_camera.Position.y -= 0.01f * dt;
			if (m_camera.Position.y < 0.0f) m_camera.Position.y = 0.0f;
		}
	}

	void Turbulent::initializeWorld()
	{

	}

	void Turbulent::initializeObjects()
	{

	}

	void Turbulent::initializePlayer()
	{

	}

}
