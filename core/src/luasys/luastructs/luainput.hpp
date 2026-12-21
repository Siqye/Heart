#pragma once

namespace heartCore {
	struct LuaInput
	{
		static bool isKeyPressed(int keykode);
		static bool isMouseButtonPressed(int keykode);
		static bool getMousePosition(double x, double y);
	};
}