#include "guielement.hpp"

namespace heartCore { namespace graphics {
namespace API {

	GUIElement::GUIElement(std::shared_ptr<StaticSprite> guiSprite) 
		: m_sprite(guiSprite)
	{ }
	
	void GUIElement::claimClickData(double x, double y) {
		m_X = std::move(x);
		m_Y = std::move(y);
	}

} } }
