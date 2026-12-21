#pragma once
#include <tuple>

namespace heartCore {
	namespace graphics::API {
		class Window;
	}

	struct LuaInput
	{
		explicit LuaInput(const graphics::API::Window& window);

		bool isKeyPressed(int keycode) const;
		bool isMouseButtonPressed(int button) const;
		std::tuple<float, float> getMousePosition() const;

	private:
		const graphics::API::Window& m_window;
	};
}
