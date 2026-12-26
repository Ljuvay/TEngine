#ifndef WINDOW_H
#define WINDOW_H

#include "../common.h"

#include <string>
#include <memory>

/*
Interesting dicussion I found about using unique_ptr for GLFWwindow
https://stackoverflow.com/questions/35793672/use-unique-ptr-with-glfwwindow
*/

namespace BackEnd {
	class Window
	{
	private:
		struct DestroyGlfwWin {
			void operator()(GLFWwindow* ptr) {
				glfwDestroyWindow(ptr);
			}
		};
		struct MouseState
		{
			double dx{}, dy{};
			double lastX{}, lastY{};
			bool firstMouse = true;
		};

	public:
		Window(int w, int h, const std::string& title);

		Window(const Window&) = delete;
		Window& operator=(const Window&) = delete;
		Window(Window&&) = delete;
		Window& operator=(Window&&) = delete;

		[[nodiscard]] GLFWwindow* getWindow() const noexcept { return m_Window.get(); }

		[[nodiscard]] int getWidth() const noexcept { return m_scr_width; }
		[[nodiscard]] int getHeight() const noexcept { return m_scr_height; }

		struct MouseDelta { double dx{}, dy{}; };
		MouseDelta consumeMouseDelta();

		void setCursor(int newCursor);
		void setCaptured(bool t);
		void toggleCaptured();

		void beginFrame();
		void endFrame();

	private:
		std::unique_ptr<GLFWwindow, DestroyGlfwWin> m_Window = nullptr;

		MouseState m_MouseData;

		int m_scr_width{ 800 };
		int m_scr_height{ 600 };

		int m_currentCursor = GLFW_ARROW_CURSOR;
		bool m_hasFocus{ true };

		// Callbacks
		static void framebufferCallback(GLFWwindow* window, int w, int h);
		static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
	};
} // namespace BackEnd
#endif // !WINDOW_H
