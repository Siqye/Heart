#pragma once
#include "../API/guielement.hpp"

namespace heartCore { namespace graphics {

	class Toggle : public API::GUIElement {
	private:
		bool m_state;
		std::shared_ptr<API::Texture> m_stateTrueTexture;
	public:
		Toggle(std::shared_ptr<API::StaticSprite> guiSprite, std::shared_ptr<API::Texture> trueStateTexture, bool startState = false);
	
		void onClick() override;
	};

} }