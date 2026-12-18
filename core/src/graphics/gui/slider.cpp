#pragma once
#include "slider.hpp"

namespace heartCore { namespace graphics {

	Slider::Slider(std::shared_ptr<API::StaticSprite> guiSprite, std::shared_ptr<API::StaticSprite> sliderSprite, float min, float max, float current) 
		: GUIElement(guiSprite), m_sliderSprite(sliderSprite), m_sMin(std::move(min)), m_sMax(std::move(max)), m_sCurrent(current)
	{}

	void Slider::onClick() {
		const maths::vec2& pos =  m_sprite->getPosition();
		const maths::vec2& size = m_sprite->getSize();
		float xSdrPos = m_X - pos.x;

		m_sliderSprite->position.x = pos.x + xSdrPos;
		m_sCurrent = maths::map(pos.x, pos.x + size.x, m_sMin, m_sMax, xSdrPos);
	}

} }