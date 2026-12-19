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
#include "graphics/gui/toggle.hpp"
#include "graphics/gui/slider.hpp"
#include "scene/scenemanager.hpp"
#include "scene/menuscene2d.hpp"
#include "scene/demoscene.hpp"

using namespace heartCore;
using namespace graphics;
using namespace graphics::API;
using namespace audio;
using namespace physics;

namespace heartCore {
	class Game {
	private:
		Window m_window;

		SceneManager m_sceneManager;
		std::unique_ptr<MenuScene> m_menuScene;
		std::unique_ptr<DemoScene> m_demoScene;

		int ups = 0;
		int fps = 0;
		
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
