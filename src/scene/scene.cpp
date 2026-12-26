#include "scene.h"

#include "util/objParser.h"

namespace Scene
{
    void SceneBase::upload(Renderer::ForwardRenderer* FR)
    {
        if (!FR) return;
        for (const sceneModel& sM : m_models)
        {
            if (!sM.ptrModel || !sM.ptrModel->gpuPtr || !sM.ptrModel->matPtr) continue;

            sM.ptrModel->matPtr->setUniform("lightPos", m_light.position);
            sM.ptrModel->matPtr->setUniform("radiance", m_light.radiance);

            Renderer::renderObject rO;
            rO.m_mesh = sM.ptrModel->gpuPtr.get();
            rO.m_material = sM.ptrModel->matPtr.get();
            rO.m_uniforms = sM.ptrModel->matPtr->uniforms;
            rO.worldTransform = sM.mTransform;
            FR->submitItem(rO);
        }
    }

	defaultScene::defaultScene(BackEnd::AssetManager& aM) : SceneBase(aM)
	{
        m_camera.Position = glm::vec3(0.0, 10.0, 10.0);
        m_camera.pitch = -45.0;

        auto model = std::make_shared<Model>();
        model->gpuPtr = m_assets->getMesh("lion_head_4k");
        model->matPtr = std::make_shared<Material>();
        model->matPtr->setShader(m_assets->getShader("BaseBRDF"));
        model->matPtr->textures.resize(8);
        model->matPtr->textures[0] = m_assets->getTexture("Concrete049_4K-PNG_Color");
        model->matPtr->textures[1] = m_assets->getTexture("Concrete049_4K-PNG_Roughness");
        model->matPtr->textures[2] = m_assets->getTexture("Concrete049_4K-PNG_NormalGL");
        model->matPtr->textures[3] = m_assets->getTexture("Concrete049_4K-PNG_Displacement");
        model->matPtr->textures[4] = m_assets->getTexture("Concrete049_4K-PNG_AmbientOcclusion");

        sceneModel catModel;
        catModel.ptrModel = model;
        catModel.mTransform.scale = glm::vec3(25.0f);
        catModel.mTransform.translation.y = 0.001f;

        m_models.push_back(catModel);
    }

	void defaultScene::processInputs(const float dt)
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
        if (Input::KeyDown(GLFW_KEY_SPACE))
        {
            m_camera.ProcessInputs(UP, dt);
        }
        if (Input::KeyDown(GLFW_KEY_LEFT_CONTROL))
        {
            m_camera.ProcessInputs(DOWN, dt);
        }
	}

	void defaultScene::update(const float dt)
	{
        const float SPEED = 30.0;
        for (auto& m : m_models)
        {
            m.mTransform.rotation.x += SPEED * dt;
            m.mTransform.rotation.y -= SPEED * dt;
            m.mTransform.rotation.z += SPEED * dt;
        }
        return;
	}

} // namespace Scene