#include "menuscene2d.hpp"

namespace heartCore {

	MenuScene::MenuScene(graphics::API::Window& window) 
		: Scene2d(window)
	{}

	void MenuScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void MenuScene::onEnter() {
		m_buttonSprite = std::make_shared<graphics::API::Sprite>(100, 100, 50, 30, std::make_shared<graphics::Texture>("test/textures/buttonTest.png"));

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
		m_sceneLayer.render();
		m_uiLayer.render();
	}
	
	void MenuScene::update() {
		for (const auto& [id, entity] : m_objects) {
			entity->update();
		}
	}

	void MenuScene::tick() {}

}
