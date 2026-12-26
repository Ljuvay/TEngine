#ifndef SCENE_H
#define SCENE_H

#include <string>
#include <memory>

#include "input/input.h"
#include "camera/camera.h"
#include "shader/shader.h"
#include "types/cTypes.h"
#include "renderer/renderer.h"
#include "assetManager/assetManager.h"
#include "common.h"

namespace Scene
{
	struct sceneModel
	{
		sceneModel() = default;

		Transform mTransform{};
		std::string alias{};
		std::shared_ptr<Model> ptrModel{};
		
		sceneModel(const sceneModel& o)
			: mTransform(o.mTransform),
			alias(o.alias),
			ptrModel(o.ptrModel ? std::make_shared<Model>(*o.ptrModel) : nullptr) 
		{
			if (ptrModel && o.ptrModel->matPtr) ptrModel->matPtr = std::make_shared<Material>(*o.ptrModel->matPtr);
		}
	};

	struct sceneLight
	{
		sceneLight() = default;
		std::string alias{};
		glm::vec3 position{};
		glm::vec3 radiance{ 5.0f };
	};

	class SceneBase
	{
	public:
		explicit SceneBase(BackEnd::AssetManager& aM) : m_assets(&aM) {}
		virtual ~SceneBase() = default;
		virtual void processInputs(const float dt) = 0;
		virtual void update(const float dt) = 0;
		void upload(Renderer::ForwardRenderer* FR);
		Camera& getCamera() { return m_camera; }
		std::vector<sceneModel>& getModels() { return m_models; };
		sceneLight& getLight() { return m_light; }
		const Camera& getCamera() const { return m_camera; }
	protected:
		Camera m_camera{};
		sceneLight m_light;
		std::vector<sceneModel> m_models;
		BackEnd::AssetManager* m_assets;
	};

	class defaultScene : public SceneBase
	{
	public:
		explicit defaultScene(BackEnd::AssetManager& aM);
		void processInputs(const float dt) override;
		void update(const float dt) override;
	private:
	};

} // namespace Scene

#endif // !SCENE_H
