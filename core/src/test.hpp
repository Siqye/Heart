#pragma once
#include <iostream>
#include "config.h"
#include "graphics/API/window.hpp"
#include "graphics/API/sprite.hpp"
#include "graphics/API/texture.hpp"
#include "graphics/layers/group.hpp"
#include "graphics/layers/levellayer.hpp"
#include "graphics/API/packetrenderer2d.hpp"
#include "graphics/API/label.hpp"
#include "graphics/API/fontmanager.hpp"
#include "audio/sound.hpp"
#include "audio/wavfile.hpp"
#include "audio/speaker.hpp"
#include "physics/physics.hpp"
#include "scene/entity2d.hpp"
#include "thread/jobsystem.h"
#include "graphics/frameanimation.hpp"
#include "graphics/atlasanimation.hpp"
#include <memory>
#include "utils/accumulatedTimer.hpp"
#include "graphics/layers/uilayer.hpp"
#include "graphics/gui/button.hpp"
<<<<<<< Updated upstream
#include "graphics/gui/toggle.hpp"
#include "graphics/gui/slider.hpp"
#include "audio/speaker.hpp"
=======
#include 
>>>>>>> Stashed changes

using namespace heartCore;
using namespace graphics;
using namespace graphics::API;
using namespace audio;
using namespace physics;

namespace heartCore {
	class Game {
	private:
		std::unique_ptr<Window> m_window;
		std::shared_ptr<Shader> m_shader;
		LevelLayer m_mainGameLayer;
		UILayer m_uiLayer;
		std::shared_ptr<Label> fpsLabel;

		std::shared_ptr<Sprite> m_buttonSprite;

		Speaker m_speaker;

		std::shared_ptr<Sound> m_winSound;

		int ups = 0;
		int fps = 0;
		std::shared_ptr<Label> upsLabel;

		Timer m_timer;
		const unsigned long long FIXED_TIMESTEP = 1000 / 60;
		Timer m_deltaTimer;

		threads::JobSystem m_jobSystem;

		// once per second
		void tick();
		// 60 times per second
		void update();
		// unlimited
		void render();
	public:
		Game(int windowWidth, int windowHeight, const char* windowTitle);

		void play();
	};
}
