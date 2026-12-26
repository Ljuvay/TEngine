#include <iostream>

#include "window.h"

namespace BackEnd
{
	Window::Window(int w, int h, const std::string& title) :
		m_scr_width(w), m_scr_height(h), m_Window(nullptr)
	{
		if (!glfwInit())
		{
			std::cerr << "[WINDOW] FAILED TO INITIALIZE GLFW\n";
			return;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		m_Window.reset(glfwCreateWindow(m_scr_width, m_scr_height, title.c_str(), nullptr, nullptr));

		if (!m_Window.get())
		{
			std::cerr << "[WINDOW] FAILED TO CREATE GLFW WINDOW\n";
			glfwTerminate();
			return;
		}

		glfwMakeContextCurrent(m_Window.get());
		glfwSwapInterval(0);

		if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
		{
			std::cerr << "[WINDOW] FAILED TO INITIALIZE GLAD\n";
			m_Window.reset();
			glfwTerminate();
			return;
		}

		glViewport(0, 0, m_scr_width, m_scr_height);
		glfwSetWindowUserPointer(m_Window.get(), this);
		glfwSetFramebufferSizeCallback(m_Window.get(), framebufferCallback);
		glfwSetCursorPosCallback(m_Window.get(), mouseCallback);
		glfwSetInputMode(m_Window.get(), GLFW_CURSOR, m_hasFocus ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
		if(glfwRawMouseMotionSupported()) glfwSetInputMode(m_Window.get(), GLFW_RAW_MOUSE_MOTION, GLFW_FALSE);
	}

	Window::MouseDelta Window::consumeMouseDelta()
	{
		MouseDelta d{ m_MouseData.dx, m_MouseData.dy };
		m_MouseData.dx = 0.0;
		m_MouseData.dy = 0.0;
		return d;
	}

	void Window::setCursor(int newCursor)
	{
		if (newCursor == m_currentCursor) return;
		m_currentCursor = newCursor;
		glfwSetCursor(m_Window.get(), glfwCreateStandardCursor(newCursor));
	}

	void Window::setCaptured(bool t)
	{
		m_hasFocus = t;
		m_MouseData.firstMouse = true;
		glfwSetInputMode(m_Window.get(), GLFW_CURSOR,
			t ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	}

	void Window::toggleCaptured()
	{
		m_hasFocus = !m_hasFocus;
		glfwSetInputMode(m_Window.get(), GLFW_CURSOR,
			m_hasFocus ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
	}


	void Window::beginFrame()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void Window::endFrame()
	{
		glfwSwapBuffers(m_Window.get());
		glfwPollEvents();
	}

	void Window::framebufferCallback(GLFWwindow* window, int w, int h)
	{
		if (!window) return;

		Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
		if (!win) { return; }

		win->m_scr_width = static_cast<float>(w);
		win->m_scr_height = static_cast<float>(h);
		glViewport(0, 0, w, h);
	}

	void Window::mouseCallback(GLFWwindow* window, double xpos, double ypos)
	{
		if (!window) return;
		Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
		if (!win) return;

		MouseState& m = win->m_MouseData;

		if (!win->m_hasFocus)
		{
			m.firstMouse = true;
			return;
		}

		if (m.firstMouse)
		{
			m.lastX = static_cast<float>(xpos);
			m.lastY = static_cast<float>(ypos);
			m.firstMouse = false;
			return;
		}

		m.dx += xpos - m.lastX;
		m.dy += m.lastY - ypos;

		m.lastX = xpos;
		m.lastY = ypos;
	}

} // namespace BackEnd
