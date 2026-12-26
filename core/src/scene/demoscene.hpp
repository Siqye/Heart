#pragma once
#include "scene2d.hpp"
#include "../graphics/API/sprite.hpp"
#include "../graphics/gui/button.hpp"
#include "../graphics/API/sprite.hpp"
#include <unordered_map>
#include <vector>

namespace heartCore {
	class LuaScriptSystem;

	class DemoScene : public Scene2d {
	private:
		std::shared_ptr<graphics::Button> m_gotoMenu;
		std::function<void()> m_reaction;
		std::shared_ptr<graphics::API::Sprite> m_buttonSprite;
		std::unique_ptr<LuaScriptSystem> m_scripts;
		maths::vec2 m_previousCursor;
		bool m_dragging = false;
		bool m_paused = false;
		bool m_spaceWasPressed = false;
		bool m_middleMouseWasPressed = false;
		std::vector<EntityId> m_selectedEntities;
		std::unordered_map<EntityId, maths::vec2> m_moveTargets;

		void updateCamera();
		void dayUpdate();

	public:

		DemoScene(graphics::API::Window& window);
		~DemoScene() override;

		void setOnClick(std::function<void()> clickCallBack);

		void onEnter() override;
		void onExit() override;

		void render() override;
		void update() override;
		void tick() override;

		const std::vector<EntityId>& getSelectedEntities() const { return m_selectedEntities; }

	};

}
