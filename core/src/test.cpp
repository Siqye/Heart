#include "test.hpp"
#include "logger/logger.hpp"
#include "audio/wavfile.hpp"

namespace heartCore {
	Game::Game(int windowWidth, int windowHeight, const char* windowTitle)
		:
		m_window(std::make_unique<Window>(windowWidth, windowHeight, windowTitle)),
		m_shader(std::make_shared<Shader>("src/shader/basic.vert", "src/shader/basic.frag")),
		m_mainGameLayer(m_shader),
		fpsLabel(std::make_shared<Label>("0 fps", 10, 0.1f, 29.0f, maths::vec4(1, 1, 1, 1), "RobotoMono.ttf")),
		upsLabel(std::make_shared<Label>("0 ups", 10, 0.1f, 28.0f, maths::vec4(1, 1, 1, 1), "RobotoMono.ttf")),
		m_buttonSprite(std::make_shared<Sprite>(30, 30, 200, 120, std::make_shared<Texture>("test/buttonTest.png"))),
		m_winSound(std::make_shared<Sound>(new audio::WAVData("test/win.wav")))
	{
		m_mainGameLayer.add(fpsLabel);
		m_mainGameLayer.add(upsLabel);

		std::shared_ptr<Sprite> sliderPanel = std::make_shared<Sprite>(400, 225, 300, 50, std::make_shared<Texture>("test/panelTest.png"));
		std::shared_ptr<Sprite> sliderSlider = std::make_shared<Sprite>(400, 200, 50, 100, std::make_shared<Texture>("test/sliderTest.png"));

		std::shared_ptr<Sprite> falseToggleStateSprite = std::make_shared<Sprite>(200, 300, 100, 100, std::make_shared<Texture>("test/checkBoxFalse.png"));
		std::shared_ptr<Texture> trueToggleStateTexture = std::make_shared<Texture>("test/checkBoxTrue.png");

		std::shared_ptr<Button> button = std::make_shared<Button>(m_buttonSprite, [this]() { m_winSound->Play(0,0,0); });
		std::shared_ptr<Toggle> toggle = std::make_shared <Toggle>(falseToggleStateSprite, trueToggleStateTexture);

		auto slider = std::make_shared<Slider>(sliderPanel, sliderSlider, 0, 20);

		m_window->addGuiElement(button);
		m_window->addGuiElement(toggle);
		m_window->addGuiElement(slider);

		m_uiLayer.add(m_buttonSprite);
		m_uiLayer.add(toggle->getSpritePTR());
		m_uiLayer.add(sliderPanel);
		m_uiLayer.add(sliderSlider);

		LOG_INFO("Engine succefuly started!");
	}

	// once per second
	void Game::tick() {
		return;
	}
	// 60 times per second
	void Game::update() {
		ups++;
	}

	// unlimited per secondw
	void Game::render() {
		m_mainGameLayer.render();
		m_uiLayer.render();
	}

	void Game::play() {
		m_timer.start();

		Accumulator accumulator(FIXED_TIMESTEP);

		while (m_window->close()) {

			if (accumulator.ready()) {
				m_jobSystem.run([this]() {
					update();
				});
				accumulator.reset();
				accumulator.start();
			}

			m_window->clear();
			render();
			m_window->update();

			fps++;
			if (m_timer.elapsed(TimeUnit::Seconds) >= 1) {
				tick();
				fpsLabel->setText(std::to_string(fps) + " fps");
				fps = 0;
				upsLabel->setText(std::to_string(ups) + " ups");
				ups = 0;
				m_timer.reset();
				m_timer.start();
			}
		}
	}
}