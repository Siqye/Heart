#include "guicontext.hpp"

namespace heartCore { namespace graphics { 
namespace API {

	GUIContext::GUIContext(maths::mat4 projectionMatrix) {}

	void GUIContext::update() {
	
	}
	
	bool GUIContext::throwMouseClick(double& x, double& y, int keycode) {
		for (const auto& element : m_elements) {
			const maths::vec2& position = element->getPosition();
			const maths::vec2 max = element->getMax();

			if (position.x <= x && x < max.x &&
				position.y <= y && y < max.y) {
				const auto target = element;
				target->claimClickData(x, y);
				target->onClick();
				return true;
			}
		}
		return false;
	}
	
	void GUIContext::throwButtonClick(int keycode) {
		for (const auto& element : m_elements) {
			if (element->getShortcut() == keycode) {
				const auto target = element;
				target->onClick();
				return;
			}
		}
	}

	void GUIContext::add(std::shared_ptr<GUIElement> element) {
		m_elements.push_back(element);
	}

	bool GUIContext::remove(const std::shared_ptr<GUIElement>& element) {
		return std::erase(m_elements, element) != 0;
	}

} } }
