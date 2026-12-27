#pragma once
#include "scene2d.hpp"
#include "../graphics/API/sprite.hpp"
#include "../graphics/gui/button.hpp"
#include <chrono>

namespace heartCore {
	class LuaScriptSystem;

	class DemoScene : public Scene2d {
	private:
		std::shared_ptr<graphics::Button> m_gotoMenu;
		std::function<void()> m_reaction;
		std::shared_ptr<graphics::API::Sprite> m_buttonSprite;
		std::unique_ptr<LuaScriptSystem> m_scripts;
		maths::vec2 m_previousCursor;
		int m_startDate;
		int m_elapsedDays;
		bool m_dragging = false;

		void updateCamera();

	public:

		DemoScene(graphics::API::Window& window);
		~DemoScene() override;

		void setOnClick(std::function<void()> clickCallBack);

		void onEnter() override;
		void onExit() override;

		void render() override;
		void update() override;
		void tick() override;

	};

}
