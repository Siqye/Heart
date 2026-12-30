#include "scene2d.hpp"
#include "../logger/logger.hpp"
#include <stdexcept>
#include <utility>

namespace heartCore {
	Scene2d::Scene2d(graphics::API::Window& window)
		: m_window(window),
		m_shader(std::make_shared<graphics::API::Shader>("src/shader/basicVert.glsl", "src/shader/basicFrag.glsl")),
		m_sceneLayer(m_shader)
	{}

	void Scene2d::onEnter() {}
	void Scene2d::onExit() {}

	void Scene2d::renderUi() {
		const auto size = m_window.getSize();
		if (size.x <= 0.0f || size.y <= 0.0f)
			return;

		m_uiLayer.setProjectionMatrix(maths::mat4::orthographic(
			0.0f, size.x, 0.0f, size.y, 10.0f, 0.0f));
		m_uiLayer.render();
	}

	Scene2d::EntityId Scene2d::addObject(std::shared_ptr<Entity2d> entity) {
		if (!entity) 
			LOG_ERROR(std::string("Scene2d requires an entity"))
		
		const EntityId id = m_nextEntityId++;
		m_sceneLayer.add(entity->getVisual());
		m_objects.emplace(id, std::move(entity));
		return id;
	}

	Scene2d::EntityId Scene2d::createEntity(
		std::shared_ptr<graphics::API::StaticSprite> visual,
		std::shared_ptr<physics::ColideBox2d> hitBox) {
		if (!visual || !hitBox)
			LOG_ERROR(std::string("Scene2d requires a visual and a hitbox"));

		return addObject(std::make_shared<Entity2d>(std::move(visual), std::move(hitBox)));
	}

	std::shared_ptr<Entity2d> Scene2d::getEntity(EntityId id) const {
		const auto it = m_objects.find(id);
		return it == m_objects.end() ? nullptr : it->second;
	}

	bool Scene2d::destroyEntity(EntityId id) {
		const auto it = m_objects.find(id);
		if (it == m_objects.end()) return false;
		m_sceneLayer.remove(it->second->getVisual());
		m_objects.erase(it);
		return true;
	}
}
