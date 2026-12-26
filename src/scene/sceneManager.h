#ifndef SCENEMANAGER_H
#define SCENEMANAGER_H

#include <iostream>
#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>

#include "assetManager/assetManager.h"
#include "scene.h"
#include "scenes/sceneTypes.h"

namespace Scene
{
	class SceneManager
	{
	public:
		SceneManager() {}
		void init(BackEnd::AssetManager& aM);

		template<typename T>
		void registerScene(const std::string& sName, BackEnd::AssetManager& aM);

		void updateCurrentScene(const float dt);

		void setScene(const std::string& sName);

		const bool hasScene(const std::string& sName) const;

		SceneBase* getCurrentScene() const;
		const std::unordered_map<std::string, std::unique_ptr<SceneBase>>& getScenes() const
		{
			return m_Scenes;
		}
	private:
		std::unordered_map<std::string, std::unique_ptr<SceneBase>> m_Scenes;
		SceneBase* m_ActiveScene = nullptr;
	};

} // namespace Scene

#endif // !SCENEMANAGER_H
