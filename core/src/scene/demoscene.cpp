#include "demoscene.hpp"
#include "../graphics/API/sprite.hpp"
#include "../luasys/luascriptsystem.hpp"

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window)
	{
	}

	DemoScene::~DemoScene() = default;

	void DemoScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void DemoScene::onEnter() {
		if (!m_scripts) {
			m_scripts = std::make_unique<LuaScriptSystem>();
			m_scripts->Init(*this);
			m_scripts->RunFile("test/entity_demo.lua");
		}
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
		for (const auto& [id, entity] : m_objects) {
			entity->update();
		}
	}

	void DemoScene::tick() {}

}
