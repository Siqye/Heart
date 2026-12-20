#include "menuscene2d.hpp"

namespace heartCore {

	MenuScene::MenuScene(graphics::API::Window& window) 
		: Scene2d(window)
	{}

	void MenuScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void MenuScene::onEnter() {
		m_buttonSprite = std::make_shared<graphics::API::Sprite>(100, 100, 50, 30, std::make_shared<graphics::Texture>("test/buttonTest.png"));

		m_gotoDemo = std::make_shared<graphics::Button>(
			m_buttonSprite,
			m_reaction
		);

		m_window.addGuiElement(m_gotoDemo);
		m_uiLayer.add(m_buttonSprite);
	}

	void MenuScene::onExit() {
		m_window.removeGuiElement(m_gotoDemo);
		m_uiLayer.remove(m_buttonSprite);
		m_buttonSprite.reset();
		m_gotoDemo.reset();
	}
	
	void MenuScene::render() {
		m_window.clear();
		m_sceneLayer.render();
		m_uiLayer.render();
		m_window.update();
	}
	
	void MenuScene::update() {
		for (int i = 0; i < m_objects.size(); i++) {
			m_objects.find(i)->second->update();
		}
	}

	void MenuScene::tick() {}

}
