#include "demoscene.hpp"
#include "../graphics/API/sprite.hpp"

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window)
	{
	}

	void DemoScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void DemoScene::onEnter() {
		m_buttonSprite = std::make_shared<graphics::API::Sprite>(100, 100, 50, 30, std::make_shared<graphics::Texture>("test/buttonTest.png"));

		m_gotoMenu = std::make_shared<graphics::Button>(
			m_buttonSprite,
			m_reaction
		);
	}


	void DemoScene::onExit() {
		m_buttonSprite.reset();
		m_gotoMenu.reset();
	}

	void DemoScene::render() {
		m_window.clear();
		m_sceneLayer.render();
		m_uiLayer.render();
		m_window.update();
	}

	void DemoScene::update() {
		for (int i = 0; i < m_objects.size(); i++) {
			m_objects.find(i)->second->update();
		}
	}

}