#pragma once
#include "API/staticsprite.hpp"

namespace heartCore { namespace graphics {
	class Sprite : public API::StaticSprite {
	public:
		Sprite(double x, double y, double width, double height, maths::vec4 color);

		Sprite(double x, double y, double width, double height, std::shared_ptr<API::Texture> texture);
	};
		
} }