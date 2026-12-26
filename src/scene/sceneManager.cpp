#include "sceneManager.h"

namespace Scene
{
	

	void SceneManager::init(BackEnd::AssetManager& aM)
	{
		registerScene<defaultScene>("defaultScene", aM);
		registerScene<Turbulent>("turbulent", aM);
		m_ActiveScene = m_Scenes["defaultScene"].get();
	}

	template<typename T>
	void SceneManager::registerScene(const std::string& sName, BackEnd::AssetManager& aM)
	{
		if (!hasScene(sName))
		{
			m_Scenes[sName] = std::make_unique<T>(aM);
		}
		else
		{
			std::cerr << "[SCENE] Scene " << sName << " cannot be registered again!\n";
		}
	}

	void SceneManager::updateCurrentScene(const float dt)
	{
		m_ActiveScene->update(dt);
	}

	void SceneManager::setScene(const std::string& sName)
	{
		if (hasScene(sName))
		{
			m_ActiveScene = m_Scenes[sName].get();
		}
		else
		{
			std::cerr << "[SCENE] Scene " << sName << " cannot be found\n";
		}
	}

	const bool SceneManager::hasScene(const std::string& sName) const
	{
		return m_Scenes.contains(sName) ? true : false;
	}

	SceneBase* SceneManager::getCurrentScene() const
	{
		if (m_ActiveScene != nullptr)
		{
			return m_ActiveScene;
		}
		else
		{
			std::cerr << "[SCENE] No active scene to fetch\n";
			return {};
		}
	}

} // namespace Scene