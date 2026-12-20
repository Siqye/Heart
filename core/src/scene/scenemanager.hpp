#pragma once
#include "scene2d.hpp"
#include <deque>

namespace heartCore {

	enum class SceneType {
		Menu,
		Game,
		Pause
	};

	class SceneManager {
	private:
		Scene2d* m_current = nullptr;
		graphics::API::Window& m_window;
	public:
		SceneManager(graphics::API::Window& window);

		void requestSwitch(Scene2d* scene);
		void applyPendingSwitch();

		void update();
		void render();
		void tick();
	};

}
