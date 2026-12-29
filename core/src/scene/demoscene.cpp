#include "demoscene.hpp"
#include "../graphics/API/sprite.hpp"
#include "../luasys/luascriptsystem.hpp"
#include "../logger/logger.hpp"
#include <cmath>

namespace heartCore {

	DemoScene::DemoScene(graphics::API::Window& window)
		: Scene2d(window),
		m_dateLabel(std::make_shared<graphics::Label>("mrazzz", 250, 1000, 100, maths::vec4(1, 1, 1, 1), std::string("arial.ttf"))),
		m_speedLabel(std::make_shared<graphics::Label>("1", 250, 1000, 130, maths::vec4(1, 1, 1, 1), std::string("RobotoMono.ttf"))),
		m_date(1000y / std::chrono::January / 1d),
		m_paused(false),
		m_beforePause(true),
		m_beforeAddSpeed(true),
		m_beforeRemoveSpeed(true),
		m_speedIndex(0)
	{
		using graphics::API::StaticSprite;
		using maths::vec2;
		using maths::vec4;

		m_dayTimeStepSpeed.push_back(1000);
		m_dayTimeStepSpeed.push_back(800);
		m_dayTimeStepSpeed.push_back(500);
		m_dayTimeStepSpeed.push_back(200);
		m_dayTimeStepSpeed.push_back(0);

		// Static regions make it easy to see what the camera is doing.
		m_sceneLayer.add(std::make_shared<StaticSprite>(
			vec2(0, 0), vec2(16, 9), vec4(0.26f, 0.48f, 0.35f, 1)));

		m_uiLayer.add(m_dateLabel);
		m_uiLayer.add(m_speedLabel);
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
		m_dayAccumulator.start();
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
		const bool dragPressed = m_window.isMouseButtonPressed(GLFW_MOUSE_BUTTON_MIDDLE);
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
		if (m_dayAccumulator.ready() && !m_paused)
		{ onDay(); }

		if (m_window.isKeyPressed(GLFW_KEY_SPACE) && m_beforePause) {
			m_paused = !m_paused;
		}
			
		if (m_window.isKeyPressed(GLFW_KEY_KP_ADD) && m_beforeAddSpeed && m_speedIndex != 4) {
			m_speedIndex++;
			m_dayTimeStep = m_dayTimeStepSpeed[m_speedIndex];
			m_dayAccumulator.setAccumulatorTime(m_dayTimeStep);

			m_speedLabel->setText(std::to_string(m_speedIndex + 1));
		} else if (m_window.isKeyPressed(GLFW_KEY_KP_SUBTRACT) && m_beforeRemoveSpeed && m_speedIndex != 0) {
			m_speedIndex--;
			m_dayTimeStep = m_dayTimeStepSpeed[m_speedIndex];
			m_dayAccumulator.setAccumulatorTime(m_dayTimeStep);

			m_speedLabel->setText(std::to_string(m_speedIndex + 1));
		}

		m_beforePause = !m_window.isKeyPressed(GLFW_KEY_SPACE);
		m_beforeAddSpeed = !m_window.isKeyPressed(GLFW_KEY_KP_ADD);
		m_beforeRemoveSpeed = !m_window.isKeyPressed(GLFW_KEY_KP_SUBTRACT);

		for (const auto& [id, entity] : m_objects) {
			entity->update();
		}
	}

	void DemoScene::tick() {}

	void DemoScene::onDay() {
		auto month_year_change = m_date.nextDay();
		if (month_year_change.first)
			onMonth();
		if (month_year_change.second)
			onYear();

		std::string currentDate = std::format("{:%d | %b | %Y}", m_date.getDate());

		m_dateLabel->setText(currentDate);
		m_dayAccumulator.reset();
		m_dayAccumulator.start();
	}

	void DemoScene::onMonth() {
	}
	
	void DemoScene::onYear() {
	}

}
