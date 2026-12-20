#pragma once
#include "scene2d.hpp"
#include "../graphics/API/sprite.hpp"
#include "../graphics/gui/button.hpp"
#include "../graphics/API/sprite.hpp"

namespace heartCore {

	class MenuScene : public Scene2d {
	private:
		std::shared_ptr<graphics::Button> m_gotoDemo;
		std::function<void()> m_reaction;
		std::shared_ptr<graphics::API::Sprite> m_buttonSprite;

	public:

		MenuScene(graphics::API::Window& window);

		void setOnClick(std::function<void()> clickCallBack);

		void onEnter() override;
		void onExit() override;

		void render() override;
		void update() override;
		void tick() override;

	};

}
