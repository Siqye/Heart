#pragma once
#include "scene2d.hpp"

namespace heartCore {

	enum class SceneType {
		Menu,
		Game,
		Pause
	};

	class SceneFactory {
	private:

	public:
		std::unique_ptr<Scene2d> createScene(SceneType type);
		void deleteScene(std::unique_ptr<Scene2d> scene);
	};

}