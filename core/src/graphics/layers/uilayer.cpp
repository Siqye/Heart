#pragma once
#include "uilayer.hpp"
#include "../API/packetrenderer2d.hpp"

namespace heartCore {namespace graphics {

	UILayer::UILayer() 
		: Layer(std::make_shared<Shader>("src/shader/basic.vert","src/shader/basic.frag"), std::make_shared<PacketRenderer>(), maths::mat4::orthographic(0, 800, 0, 600, 10, 0))
	{
		m_rightTC.push_back(maths::vec2(0, 1));
		m_rightTC.push_back(maths::vec2(0, 0));
		m_rightTC.push_back(maths::vec2(1, 0));
		m_rightTC.push_back(maths::vec2(1, 1));
	}
	
	void UILayer::add(std::shared_ptr<StaticSprite> sprite) {
		sprite->setTC(m_rightTC);
		m_sprites.push_back(sprite);
	}

} }