#include "userinput.hpp"

namespace heartCore { namespace graphics { 
	UserInput::UserInput(std::shared_ptr<API::Window> context, maths::mat4 projectionMatrix)
		: m_contextWindow(m_contextWindow), m_projectionMatrix(projectionMatrix)
	{}

	void UserInput::add(std::shared_ptr<API::StaticSprite> sprite, std::function<void()> reaction, int shortcut) {
		if (sprite == nullptr) {
			LOG_ERROR("Sprite in user input is NULL");
			return;
		}

		UserInterfaceData uid;
		uid.sprite = sprite;
		uid.clickReacion = reaction;
		uid.shortcut = shortcut;

		m_reactionSet.push_back(uid);

	}

	void UserInput::changeContext(std::shared_ptr<API::Window> context) {
		m_contextWindow = context;
	}

	void UserInput::throwMouseClick(const double& x, const double& y) {
		
	}

	void UserInput::throwButtonClick(int button) {
	
	}

} }