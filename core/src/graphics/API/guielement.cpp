#include "guielement.hpp"

namespace heartCore { namespace graphics {
namespace API {

	GUIElement::GUIElement(std::shared_ptr<StaticSprite> guiSprite) 
		: m_sprite(guiSprite), m_min(guiSprite->getPosition()), m_max(guiSprite->getPosition() + guiSprite->getSize())
	{ }
	
} } }