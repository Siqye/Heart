#pragma once
#include "entity2d.hpp"
#include "camera2d.hpp"
#include "../graphics/API/window.hpp"
#include "../physics/boxmanager.hpp"
#include "../graphics/layers/levellayer.hpp"
#include "../graphics/layers/uilayer.hpp"
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace heartCore {

	class Scene2d {
	public:
		using EntityId = std::uint64_t;

	protected:
		std::unordered_map<EntityId, std::shared_ptr<Entity2d>> m_objects;
		Camera2d m_camera;
		std::shared_ptr<graphics::API::Shader> m_shader;
		graphics::API::Window& m_window;
		
		graphics::LevelLayer m_sceneLayer;
		graphics::UILayer m_uiLayer;
		physics::ColideManager2d m_physManager;

		void renderUi();

	private:
		EntityId m_nextEntityId = 1;
		
	public:
		Scene2d(graphics::API::Window& window);
		virtual ~Scene2d() = default;
		Scene2d(const Scene2d&) = delete; 
		Scene2d& operator=(const Scene2d&) = delete;

		virtual void onEnter();
		virtual void onExit();

		const graphics::API::Window& getWindow() const { return m_window; }

		EntityId addObject(std::shared_ptr<Entity2d> entity);
		EntityId createEntity(std::shared_ptr<graphics::API::StaticSprite> visual,
			std::shared_ptr<physics::ColideBox2d> hitBox);

		std::shared_ptr<Entity2d> getEntity(EntityId id) const;
		bool destroyEntity(EntityId id);

		virtual void update() = 0;
		virtual void tick() = 0;
		virtual void render() = 0;
	};
}
