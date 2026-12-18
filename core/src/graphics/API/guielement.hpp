#pragma once
#include "../../maths/maths.hpp"
#include <iostream>
#include <memory>
#include "staticsprite.hpp"

namespace heartCore { namespace graphics {
namespace API {

	class GUIElement {
	protected:
		std::shared_ptr<StaticSprite> m_sprite;
		double m_X, m_Y;
	private:
		int m_shortcut = -1;

	public:
		GUIElement(std::shared_ptr<StaticSprite> guiSprite);

		virtual void onClick() {
			std::cout << "guiElement clicked!\n";
		}

		void claimClickData(double x, double y);

		inline const int& getShortcut() { return m_shortcut; }
		inline const maths::vec2& getPosition() const { return m_sprite->getPosition(); }
		inline maths::vec2 getMax() const { return getPosition() + m_sprite->getSize(); }
		inline std::shared_ptr<StaticSprite> getSpritePTR() { return m_sprite; }
	};

} } }
