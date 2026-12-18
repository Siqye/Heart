#pragma once
#include "../API/guielement.hpp"

namespace heartCore { namespace graphics {

	class Slider : public API::GUIElement {
	private:
		float m_sMin, m_sMax, m_sCurrent; // s - slider
		std::shared_ptr<API::StaticSprite> m_sliderSprite;
	public:
		Slider(std::shared_ptr<API::StaticSprite> guiSprite, std::shared_ptr<API::StaticSprite> sliderSprite, float min, float max, float current = 0);

		void onClick() override;
	};

} }