#pragma once
#include "uilayer.hpp"
#include "../API/packetrenderer2d.hpp"

namespace heartCore {namespace graphics {

	UILayer::UILayer() 
		: Layer(std::make_shared<Shader>("src/shader/basicVert.glsl","src/shader/basicFrag.glsl"), std::make_shared<PacketRenderer>(), maths::mat4::orthographic(0, 1280, 0, 720, 10, 0))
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