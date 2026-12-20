#include "scenemanager.hpp"

namespace heartCore {
	SceneManager::SceneManager(graphics::API::Window& window) 
		: m_window(window)
	{ }

	void SceneManager::requestSwitch(Scene2d* scene) {
		if (m_current)
			m_current->onExit();
		
		m_current = scene;
	}

	void SceneManager::applyPendingSwitch() {
		m_current->onEnter();
	}

	void SceneManager::update() {
		m_current->update();
	}
	
	void SceneManager::render() {
		m_current->render();
	}
	
	void SceneManager::tick() {
		m_current->tick();
	}
}