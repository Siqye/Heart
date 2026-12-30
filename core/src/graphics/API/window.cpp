#include "window.hpp"
#include "../../logger/logger.hpp"
#include <utility>

namespace heartCore { namespace graphics {
	namespace API {

	Window::Window(int width, int height, const char* title) 
		: m_width(width), m_height(height), m_title(title), m_guiContext(maths::mat4::orthographic(0, m_width,0, height,10,0))
	{
		m_closed = !init();
		m_mouseX = 0.0;
		m_mouseY = 0.0;
		for (int i = 0; i < MAX_KEYS; i++) {
			m_keyboardArrayKeys[i] = false;
		}
		for (int i = 0; i < MAX_MOUSE_BUTTONS; i++) {
			m_mouseArrayButtons[i] = false;
		}
	}

	Window::~Window()
	{
		glfwDestroyWindow(m_window);
		glfwTerminate();
	}

	void Window::clear() const
	{
		int width, height;
		glfwGetFramebufferSize(m_window, &width, &height);
		glViewport(0, 0, width, height);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		//glClear(GL_COLOR_BUFFER_BIT);
	}

	void Window::update() const
	{
		glfwSwapBuffers(m_window);
		glfwPollEvents();
	}

	void Window::addGuiElement(std::shared_ptr<GUIElement> element) {
		m_guiContext.add(element);
	}

	bool Window::removeGuiElement(const std::shared_ptr<GUIElement>& element) {
		return m_guiContext.remove(element);
	}

	bool Window::close()
	{
		m_closed = glfwWindowShouldClose(m_window);
		return !m_closed;
	}
	bool Window::init()
	{
		if (!glfwInit()) 
		{
			LOG_FATAL("GLFW initialization error");
			return false;
		}

		glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
		glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

		m_window = glfwCreateWindow(m_width, m_height, m_title, nullptr, nullptr);

		if (!m_window) {
			LOG_FATAL("Failed to create window");
			return false;
		}

		glfwSetWindowUserPointer(m_window, this);
		glfwSetKeyCallback(m_window, key_callback);
		glfwSetMouseButtonCallback(m_window, mouse_button_callback);
		glfwSetCursorPosCallback(m_window, cursor_position_callback);
		glfwSetScrollCallback(m_window, scroll_callback);

		
		glfwMakeContextCurrent(m_window);

		if (glewInit() != GLEW_OK) {
			LOG_FATAL("Failed to initalaze GLEW");
			return false;
		}

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		return true;
	}

	void Window::key_callback(GLFWwindow* window, int key, int scancode, int action, int mods)
	{
		if (key < 0 || key >= MAX_KEYS) return;

		Window* win = (Window*)glfwGetWindowUserPointer(window);
		win->m_keyboardArrayKeys[key] = action != GLFW_RELEASE;
		if (action == GLFW_PRESS)
			win->m_guiContext.throwButtonClick(key);
	}

	void Window::mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
	{
		if (button < 0 || button >= MAX_MOUSE_BUTTONS) return;

		Window* win = (Window*)glfwGetWindowUserPointer(window);
		win->m_mouseArrayButtons[button] = action != GLFW_RELEASE;
		if (button != GLFW_MOUSE_BUTTON_LEFT || action != GLFW_PRESS) return;

		double x, y;
		glfwGetCursorPos(window, &x, &y);
		if (!win->m_guiContext.throwMouseClick(x, y, button))
			win->m_unhandledClick = maths::vec2(static_cast<float>(x), static_cast<float>(y));
	}

	bool Window::isKeyPressed(int keycode) const {
		if (keycode < 0 || keycode >= MAX_KEYS) return false;
		return m_keyboardArrayKeys[keycode];
	}
	bool Window::isMouseButtonPressed(int button) const {
		if (button < 0 || button >= MAX_MOUSE_BUTTONS) return false;
		return m_mouseArrayButtons[button];
	}
	void Window::getMousePosition(double& x, double& y) const {
		x = m_mouseX;
		y = m_mouseY;
	}

	maths::vec2 Window::getSize() const {
		int width, height;
		glfwGetWindowSize(m_window, &width, &height);
		return {static_cast<float>(width), static_cast<float>(height)};
	}

	double Window::takeScrollDelta() {
		return std::exchange(m_scrollDelta, 0.0);
	}

	std::optional<maths::vec2> Window::takeUnhandledClick() {
		return std::exchange(m_unhandledClick, std::nullopt);
	}

	void Window::scroll_callback(GLFWwindow* window, double, double yoffset) {
		auto* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
		win->m_scrollDelta += yoffset;
	}

	void Window::cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
	{
		Window* win = (Window*)glfwGetWindowUserPointer(window);
		win->m_mouseX = xpos;
		win->m_mouseY = ypos;
	}
	}
} }
