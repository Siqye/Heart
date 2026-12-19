#pragma once
#include "scene2d.hpp"
#include <deque>

namespace heartCore {

	class SceneManager {
	private:
		std::deque<Scene2d> sceneQueue;
		std::unique_ptr<Scene2d> m_current;
	public:
		SceneManager(graphics::API::Window& window);

		void requestSwitch(factory);
		void applyPendingSwitch();
	};

}