#pragma once
#include "../API/guielement.hpp"
#include <functional>

namespace heartCore { namespace graphics {

	class Button : public API::GUIElement {

	private:
		bool m_avaible;
		std::function<void()> m_job;

	public:
		Button(std::shared_ptr<API::StaticSprite> sprite, std::function<void()> job);

		void onClick() override;
	};

} }