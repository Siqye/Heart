#pragma once
#include "layer.hpp"

namespace heartCore { namespace graphics {

	class UILayer : public Layer {
	private:
		std::vector<maths::vec2> m_rightTC;
	public:
		UILayer();

		void add(std::shared_ptr<StaticSprite> sprite) override;
	};

} }