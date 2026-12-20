#include "test.hpp"
#include "logger/logger.hpp"
#include "audio/wavfile.hpp"

namespace heartCore {
	Game::Game(int windowWidth, int windowHeight, const char* windowTitle)
		: m_window(windowWidth, windowHeight, windowTitle),
		m_sceneManager(m_window),
		m_demoScene(std::make_unique<DemoScene>(m_window)),
		m_menuScene(std::make_unique<MenuScene>(m_window))
	{
		m_menuScene->setOnClick([this]() {
			m_sceneManager.requestSwitch(m_demoScene.get());
			std::cout << "switched to demo\n";
			m_sceneManager.applyPendingSwitch();
		});

		m_demoScene->setOnClick([this]() {
			m_sceneManager.requestSwitch(m_menuScene.get());
			std::cout << "switched to menu\n";
			m_sceneManager.applyPendingSwitch();
		});

		m_sceneManager.requestSwitch(m_menuScene.get());
		m_sceneManager.applyPendingSwitch();

		LOG_INFO("Engine succefuly started!");
	}

	// once per second
	void Game::tick() {
		m_sceneManager.tick();
		return;
	}
	// 60 times per second
	void Game::update() {
		//m_sceneManager.update();
		m_jobSystem.run([this]() { m_sceneManager.update(); });
		ups++;
	}

	// unlimited per secondw
	void Game::render() {
		m_sceneManager.render();
	}

	void Game::play() {
		m_timer.start();

		Accumulator accumulator(FIXED_TIMESTEP);

		while (m_window.close()) {

			if (accumulator.ready()) {
				m_jobSystem.run([this]() {
					update();
				});
				accumulator.reset();
				accumulator.start();
			}

			m_window.clear();
			render();
			m_window.update();

			fps++;
			if (m_timer.elapsed(TimeUnit::Seconds) >= 1) {
				tick();
				m_timer.reset();
				m_timer.start();
			}
		}
	}
}