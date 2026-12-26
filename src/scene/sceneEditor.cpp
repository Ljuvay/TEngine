#include "sceneEditor.h"
#include <glm/gtc/type_ptr.hpp>
#include <variant>

namespace Scene
{
	void SceneEditor::init(BackEnd::Window* g_window)
	{
		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		ImGuiIO& io = ImGui::GetIO();
		io.BackendFlags |= ImGuiBackendFlags_HasGamepad;
		io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

		ImGui::StyleColorsDark();

		ImGui_ImplGlfw_InitForOpenGL(g_window->getWindow(), true);
		ImGui_ImplOpenGL3_Init("#version 450");
	}

	void SceneEditor::beginFrame()
	{
		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		beginDockSpace();
	}

	void SceneEditor::displayEngine(const float& fps, const float& frameTime)
	{
		ImGui::Begin("Engine");
		ImGui::Separator();
		ImGui::Text("FPS: %.1f", fps);
		ImGui::Text("Frame Time: %.2f ms", frameTime);
		
		ImGui::Separator();
		ImGui::Text("Scenes");
		if (m_SceneManager)
		{
			SceneBase* activeScene = m_SceneManager->getCurrentScene();

			std::string currentName = "None";

			for (const auto& [name, scene] : m_SceneManager->getScenes())
			{
				if (scene.get() == activeScene)
				{
					currentName = name; break;
				}
			}
			if (ImGui::BeginCombo("Active Scene", currentName.c_str()))
			{
				for (const auto& [name, scene] : m_SceneManager->getScenes())
				{
					bool selected = scene.get() == activeScene;

					if (ImGui::Selectable(name.c_str(), selected))
					{
						m_SceneManager->setScene(name);
					}

					if (selected) ImGui::SetItemDefaultFocus();
				}
				ImGui::EndCombo();
			}
		}

		ImGui::End();
	}

	void SceneEditor::displayScene()
	{
		if (!m_SceneManager) return;
		m_ActiveScene = m_SceneManager->getCurrentScene();
		if (!m_ActiveScene) return;

		ImGui::Begin("Current Scene");
		ImGui::DragFloat3("Light Position", glm::value_ptr(m_ActiveScene->getLight().position), 0.1f);
		ImGui::DragFloat3("Light Radiance", glm::value_ptr(m_ActiveScene->getLight().radiance), 0.1f);

		ImGui::Separator();
		if (!ImGui::CollapsingHeader("Objects")) { ImGui::End(); return; }

		ImGui::Indent();
		auto& models = m_ActiveScene->getModels();
		for (size_t i{}; i < models.size(); i++)
		{
			auto& inst = models[i];
			if (ImGui::CollapsingHeader((inst.alias + "##" + std::to_string(i)).c_str()))
			{
				ImGui::Text("Transform");
				ImGui::DragFloat3(("Translation##" + std::to_string(i)).c_str(), glm::value_ptr(inst.mTransform.translation), 0.1f);
				ImGui::Text("Rotate");
				ImGui::DragFloat3(("Rotation##" + std::to_string(i)).c_str(), glm::value_ptr(inst.mTransform.rotation), 0.1f);
				ImGui::Text("Scale");
				ImGui::DragFloat3(("Scale##" + std::to_string(i)).c_str(), glm::value_ptr(inst.mTransform.scale), 0.1f);

				ImGui::Separator();
				ImGui::Text("Material");

				auto& shaders = m_Assets->getShaders();
				auto& textures = m_Assets->getTextures();

				const char* currentShader = "None";

				for (const auto& shader : shaders)
				{
					if (shader.second == inst.ptrModel->matPtr->shader) {
						currentShader = shader.first.c_str(); break;
					}
				}

				if (ImGui::BeginCombo(("Shader##" + std::to_string(i)).c_str(), currentShader))
				{
					for (const auto& shader : shaders)
					{
						bool selected = (inst.ptrModel->matPtr->shader == shader.second);
						if (ImGui::Selectable(shader.first.c_str(), selected))
						{
							if (!selected) {
								inst.ptrModel->matPtr->setShader(shader.second);
							}
						}
						if (selected) ImGui::SetItemDefaultFocus();
					}
					ImGui::EndCombo();
				}

				ImGui::Separator();
				ImGui::Text("Textures");
				auto& materialTextures = inst.ptrModel->matPtr->textures;

				for (size_t t{}; t < materialTextures.size(); t++)
				{
					std::string label = "Texture " + std::to_string(t);
					const char* currentTexture = "None";
					for (const auto& texture : textures)
					{
						if (texture.second == materialTextures[t])
						{
							currentTexture = texture.first.c_str(); break;
						}
					}
					if (ImGui::BeginCombo((label + "##" + std::to_string(i)).c_str(), currentTexture))
					{
						if (ImGui::Selectable("None", materialTextures[t] == nullptr)) { materialTextures[t] = nullptr; }
						for (const auto& texture : textures)
						{
							bool selected = (materialTextures[t] == texture.second);
							if (ImGui::Selectable(texture.first.c_str(), selected))
							{
								materialTextures[t] = texture.second;
							}
							if (selected) ImGui::SetItemDefaultFocus();
						}
						ImGui::EndCombo();
					}
				}

				ImGui::Text("Uniforms");
				for (auto& uniform : inst.ptrModel->matPtr->uniforms)
				{
					if (!uniform.editable) continue;
					const std::string& name = uniform.name;
					auto& value = uniform.value;

					ImGui::Text(name.c_str());
					if (std::holds_alternative<float>(value))
					{
						float& f = std::get<float>(value);
						ImGui::DragFloat((name + "##" + std::to_string(i)).c_str(), &f, 0.1f);
					}
					else if (std::holds_alternative<int>(value))
					{
						int& in = std::get<int>(value);
						ImGui::DragInt((name + "##" + std::to_string(i)).c_str(), &in, 1);

					}
					else if (std::holds_alternative<bool>(value))
					{
						bool& b = std::get<bool>(value);
						ImGui::Checkbox((name + "##" + std::to_string(i)).c_str(), &b);
					}
					else if (std::holds_alternative<glm::vec2>(value))
					{
						glm::vec2& v = std::get<glm::vec2>(value);
						ImGui::DragFloat2((name + "##" + std::to_string(i)).c_str(), glm::value_ptr(v), 0.1f);
					}
					else if (std::holds_alternative<glm::vec3>(value))
					{
						glm::vec3& v = std::get<glm::vec3>(value);
						ImGui::DragFloat3((name + "##" + std::to_string(i)).c_str(), glm::value_ptr(v), 0.1f);
					}
					else if (std::holds_alternative<glm::vec4>(value))
					{
						glm::vec4& v = std::get<glm::vec4>(value);
						ImGui::DragFloat4((name + "##" + std::to_string(i)).c_str(), glm::value_ptr(v), 0.1f);
					}
				}
			}

		}


		ImGui::End();
	}

	void SceneEditor::endFrame()
	{
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
	}

	void SceneEditor::beginDockSpace()
	{
		ImGuiWindowFlags windowFlags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking |
			ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize |
			ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus |
			ImGuiWindowFlags_NoBackground;

		const ImGuiViewport* viewport = ImGui::GetMainViewport();

		ImGui::SetNextWindowPos(viewport->WorkPos);
		ImGui::SetNextWindowSize(viewport->WorkSize);
		ImGui::SetNextWindowViewport(viewport->ID);

		ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
		ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);

		ImGui::Begin("DockSpace", nullptr, windowFlags);

		ImGui::PopStyleVar(2);

		ImGuiID dockspaceID = ImGui::GetID("MyDockSpace");

		ImGui::DockSpace(dockspaceID, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);
	
		ImGui::End();
	}


} // !namespace Scene