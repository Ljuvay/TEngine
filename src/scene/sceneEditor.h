#ifndef SCENEEDITOR_H
#define SCENEEDITOR_H

#include <ImGui/imgui.h>
#include <ImGui/imgui_impl_glfw.h>
#include <ImGui/imgui_impl_opengl3.h>

#include "assetManager/assetManager.h"
#include "sceneManager.h"
#include "scene.h"
#include "types/cTypes.h"
#include "common.h"

class Window;

/*
DISCLAIMER:

I assume an implementation like this will be very limited to what it can do, and
eventually it should inherit from a larger ImGui editor and this
would be a sub-module of the larget editor.

*/

namespace Scene
{
	class SceneEditor
	{
	public:
		void init(BackEnd::Window* g_window);
		void setScene(SceneBase* newScene) { this->m_ActiveScene = newScene; }
		void setSceneManager(SceneManager* manager) { this->m_SceneManager = manager; }
		void setAssets(BackEnd::AssetManager* assets) { this->m_Assets = assets; }
		void beginFrame();
		void displayEngine(const float& fps, const float& frameTime);
		void displayScene();
		void endFrame();

	private:
		void beginDockSpace();
		SceneBase* m_ActiveScene = nullptr;
		SceneManager* m_SceneManager = nullptr;
		BackEnd::AssetManager* m_Assets = nullptr;
	};



} // !namespace Scene

#endif // !SCENEEDITOR_H
