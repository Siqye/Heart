#include "guicontext.hpp"

namespace heartCore { namespace graphics { 
namespace API {

	GUIContext::GUIContext(maths::mat4 projectionMatrix) {}

	void GUIContext::update() {
	
	}
	
	void GUIContext::throwMouseClick(double& x, double& y, int keycode) {
		for (int i = 0; i < m_elements.size(); i++) {
			const maths::vec2& position = m_elements[i]->getPosition();
			const maths::vec2 max = m_elements[i]->getMax();

			if (position.x <= x && x < max.x &&
				position.y <= y && y < max.y) {
				m_elements[i]->claimClickData(x, y);
				m_elements[i]->onClick();
				return;
			}
		}
	}
	
	void GUIContext::throwButtonClick(int keycode) {
		for (int i = 0; i < m_elements.size(); i++) {
			if (m_elements[i]->getShortcut() == keycode) {
				m_elements[i]->onClick();
				return;
			}
		}
	}

	void GUIContext::add(std::shared_ptr<GUIElement> element) {
		m_elements.push_back(element);
	}

} } }
