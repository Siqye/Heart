#pragma once
#include "../../maths/maths.hpp"
#include <memory>
#include "staticsprite.hpp"

namespace heartCore { namespace graphics {
namespace API {

	class GUIElement {
	private:
		const maths::vec2& m_min;
		const maths::vec2 m_max;

		std::shared_ptr<StaticSprite> m_sprite;
	public:
		GUIElement(std::shared_ptr<StaticSprite> guiSprite);

		virtual void onClick(bool) {}
		virtual void onChangeD(bool) {}
		virtual void onChangeA(float) {}
	};

} } }