#pragma once
#include "API/staticsprite.hpp"
#include "API/font.hpp"

namespace heartCore { namespace graphics {
	class Label : public API::StaticSprite {
	private:
		std::string m_text;
		int m_scale;
		std::string m_font;

	public:
		Label(std::string labelText, int scale, float x, float y, maths::vec4 color, std::string font);

		void submit(API::Renderer2D* renderer) const override;

		void setScale(int scale);
		void setText(std::string text);
		void setFont(std::string font);
	};
} } 
