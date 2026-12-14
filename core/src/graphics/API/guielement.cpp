#include "guielement.hpp"

namespace heartCore { namespace graphics {
namespace API {

	GUIElement::GUIElement(std::shared_ptr<StaticSprite> guiSprite) 
		: m_sprite(guiSprite), m_min(m_sprite->getPosition()), m_max(m_min + m_sprite->getSize())
	{ }
	
} } }