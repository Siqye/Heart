#pragma once
#include "uilayer.hpp"
#include "../API/packetrenderer2d.hpp"

namespace heartCore {namespace graphics {

	UILayer::UILayer() 
		: Layer(std::make_shared<Shader>("src/shader/basic.vert","src/shader/basic.frag"), std::make_shared<PacketRenderer>(), maths::mat4::orthographic(0, 800, 0, 600, 10, 0))
	{}
	

} }