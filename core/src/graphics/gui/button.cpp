#include "button.hpp"

namespace heartCore { namespace graphics {
	Button::Button(std::shared_ptr<API::StaticSprite> sprite, std::function<void()> job)
		: GUIElement(sprite), m_avaible(true), m_job(job)
	{ }

	void Button::onClick() {
		m_job();
	}
} }