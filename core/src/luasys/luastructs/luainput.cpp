#include "luainput.hpp"
#include "../../graphics/API/window.hpp"

namespace heartCore {
	LuaInput::LuaInput(const graphics::API::Window& window)
		: m_window(window)
	{}

	bool LuaInput::isKeyPressed(int keycode) const {
		return m_window.isKeyPressed(keycode);
	}

	bool LuaInput::isMouseButtonPressed(int button) const {
		return m_window.isMouseButtonPressed(button);
	}

	std::tuple<float, float> LuaInput::getMousePosition() const {
		double x, y;
		m_window.getMousePosition(x, y);
		return { static_cast<float>(x), static_cast<float>(y) };
	}
}
