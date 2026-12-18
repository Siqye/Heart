#include "toggle.hpp"
#include <utility>

namespace heartCore { namespace graphics {

	Toggle::Toggle(std::shared_ptr<API::StaticSprite> guiSprite, std::shared_ptr<API::Texture> trueStateSprite, bool startState) 
		: GUIElement(guiSprite), m_stateTrueTexture(trueStateSprite), m_state(startState)
	{}

	void Toggle::onClick() {
		m_state = !m_state;
		auto tempTexture = m_sprite->getTexture();
		m_sprite->setTexture(m_stateTrueTexture);
		m_stateTrueTexture = tempTexture;
	}

} }