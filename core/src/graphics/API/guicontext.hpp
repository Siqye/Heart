#pragma once
#include <vector>
#include "guielement.hpp"

namespace heartCore { namespace graphics {
namespace API {

	class GUIContext {
	private:
		maths::mat4 m_projectionMatrix;
		std::vector<std::shared_ptr<GUIElement>> m_elements;
	public:
		GUIContext(maths::mat4 projectionMatrix);


		void update();
	};

} } }