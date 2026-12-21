#include "demoscene.hpp"
#include "../graphics/API/sprite.hpp"
#include "../luasys/luascriptsystem.hpp"
#include "../logger/logger.hpp"
#include <cmath>

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window)
	{
		using graphics::API::StaticSprite;
		using maths::vec2;
		using maths::vec4;

		// Static regions make it easy to see what the camera is doing.
		m_sceneLayer.add(std::make_shared<StaticSprite>(
			vec2(8, 8), vec2(13, 9), vec4(0.26f, 0.48f, 0.35f, 1)));
		m_sceneLayer.add(std::make_shared<StaticSprite>(
			vec2(21, 8), vec2(10, 9), vec4(0.61f, 0.39f, 0.25f, 1)));
		m_sceneLayer.add(std::make_shared<StaticSprite>(
			vec2(12, 17), vec2(19, 7), vec4(0.30f, 0.40f, 0.61f, 1)));
	}

	DemoScene::~DemoScene() = default;

	void DemoScene::setOnClick(std::function<void()> clickCallBack) {
		m_reaction = std::move(clickCallBack);
	}

	void DemoScene::onEnter() {
		m_camera = Camera2d({20.0f, 15.0f});
		m_camera.zoom(20.0f);
		m_dragging = false;
		m_window.takeScrollDelta();
		m_window.takeUnhandledClick();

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
		while (!m_objects.empty())
			destroyEntity(m_objects.begin()->first);
		m_buttonSprite.reset();
		m_gotoMenu.reset();
	}

	void DemoScene::render() {
		updateCamera();
		m_sceneLayer.setProjectionMatrix(m_camera.projection());
		m_sceneLayer.render();
		renderUi();
	}

	void DemoScene::updateCamera() {
		m_camera.setViewportSize(m_window.getSize());

		double x, y;
		m_window.getMousePosition(x, y);
		const maths::vec2 cursor(static_cast<float>(x), static_cast<float>(y));
		const bool dragPressed = m_window.isMouseButtonPressed(GLFW_MOUSE_BUTTON_RIGHT);
		if (dragPressed && m_dragging)
			m_camera.pan(cursor - m_previousCursor);
		m_previousCursor = cursor;
		m_dragging = dragPressed;

		const double scroll = m_window.takeScrollDelta();
		if (scroll != 0.0)
			m_camera.zoomAt(cursor, static_cast<float>(std::pow(1.2, scroll)));

		if (const auto click = m_window.takeUnhandledClick()) {
			const auto world = m_camera.screenToWorld(*click);
			LOG_INFO("World click: (" + std::to_string(world.x) + ", " + std::to_string(world.y) + ")");
		}
	}

	void DemoScene::update() {
		for (const auto& [id, entity] : m_objects) {
			entity->update();
		}
	}

	void DemoScene::tick() {}

}
