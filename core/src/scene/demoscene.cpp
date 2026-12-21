#include "demoscene.hpp"
#include "../graphics/API/sprite.hpp"
#include "../luasys/luascriptsystem.hpp"

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window)
	{}

	DemoScene::~DemoScene() = default;

	void DemoScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void DemoScene::onEnter() {
		if (!m_scripts) {
			m_scripts = std::make_unique<LuaScriptSystem>();
			m_scripts->Init(*this);
		//	m_scripts->RunFile("test/lua/entity_demo.lua");
		}
		m_buttonSprite = std::make_shared<graphics::API::Sprite>(100, 100, 50, 30, std::make_shared<graphics::Texture>("test/textures/buttonTest.png"));
		
		if (m_scripts)
			m_scripts->RunFile("test/lua/entity_demo.lua");
		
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
		m_objects.clear();
		m_buttonSprite.reset();
		m_gotoMenu.reset();
	}

	void DemoScene::render() {
		m_sceneLayer.render();
		m_uiLayer.render();
	}

	void DemoScene::update() {
		for (const auto& [id, entity] : m_objects) {
			entity->update();
		}
	}

	void DemoScene::tick() {}

}
