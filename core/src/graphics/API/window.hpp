#pragma once
#include <glew.h>
#include <glfw3.h>
#include <iostream>
#include <optional>
#include "guicontext.hpp"
#include "guielement.hpp"

#define MAX_KEYS 1024
#define MAX_MOUSE_BUTTONS 32

namespace heartCore { namespace graphics {
	namespace API {
	class Window
	{
	private:
		bool m_closed;
		int m_width, m_height;
		double m_mouseX, m_mouseY;
		double m_scrollDelta = 0.0;
		std::optional<maths::vec2> m_unhandledClick;
		const char* m_title;
		bool m_keyboardArrayKeys[MAX_KEYS], m_mouseArrayButtons[MAX_MOUSE_BUTTONS];
		GLFWwindow* m_window;
		GUIContext m_guiContext;

	public:
		Window(int width, int height, const char* title);
		~Window();
		void clear() const;
		void update() const;
		bool close();
		bool isKeyPressed(int keycode) const;
		bool isMouseButtonPressed(int button) const;
		void getMousePosition(double& x, double& y) const;
		maths::vec2 getSize() const;
		double takeScrollDelta();
		std::optional<maths::vec2> takeUnhandledClick();
		void addGuiElement(std::shared_ptr<GUIElement> element);
		bool removeGuiElement(const std::shared_ptr<GUIElement>& element);

	private:
		static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
		static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
		static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
		static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
		bool init();

	};
	}
} }
