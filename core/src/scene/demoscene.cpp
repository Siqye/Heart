#include "demoscene.hpp"

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window)
	{
	}

	void DemoScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void DemoScene::onEnter() {
		m_buttonSprite = std::make_shared<graphics::API::Sprite>(150, 130, 50, 30, std::make_shared<graphics::Texture>("test/buttonTest.png"));

		m_gotoMenu = std::make_shared<graphics::Button>(
			m_buttonSprite,
			m_reaction
		);

		m_window.addGuiElement(m_gotoMenu);
		m_uiLayer.add(m_buttonSprite);
	}

	void DemoScene::onExit() {
		m_window.removeGuiElement(m_gotoMenu);
		m_uiLayer.remove(m_buttonSprite);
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

	void DemoScene::tick() {}

}
