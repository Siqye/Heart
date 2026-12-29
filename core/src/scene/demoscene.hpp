#pragma once
#include "scene2d.hpp"
#include "../graphics/API/sprite.hpp"
#include "../graphics/gui/button.hpp"
#include "gamedate.hpp"
#include "../utils/accumulatedTimer.hpp"
#include "../graphics/label.hpp"
#include <chrono>
#include <format>

namespace heartCore {
	class LuaScriptSystem;

	using std::chrono::operator""y;
	using std::chrono::operator""d;

	class DemoScene : public Scene2d {
	private:
		std::shared_ptr<graphics::Button> m_gotoMenu;
		std::function<void()> m_reaction;
		std::shared_ptr<graphics::API::Sprite> m_buttonSprite;
		std::unique_ptr<LuaScriptSystem> m_scripts;
		maths::vec2 m_previousCursor;
		GameDate m_date;
		double m_dayTimeStep = 10000 / 60;
		int m_speedIndex;
		Accumulator m_dayAccumulator = Accumulator { m_dayTimeStep };
		std::shared_ptr<graphics::Label> m_dateLabel;
		std::shared_ptr<graphics::Label> m_speedLabel;
		bool m_dragging = false;
		bool m_paused;
		bool m_beforePause;
		bool m_beforeAddSpeed;
		bool m_beforeRemoveSpeed;

		std::vector<float> m_dayTimeStepSpeed;

		void updateCamera();
		
		// stategy updates
		void onDay();
		void onMonth();
		void onYear();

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
