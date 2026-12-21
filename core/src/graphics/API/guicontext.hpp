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
		GUIContext(const GUIContext&) = default;
		GUIContext(GUIContext&&) = default;
		~GUIContext() = default;

		void update();
		bool throwMouseClick(double& x, double& y, int keycode);
		void throwButtonClick(int keycode);

		void add(std::shared_ptr<GUIElement> element);
		bool remove(const std::shared_ptr<GUIElement>& element);
	};

} } }
