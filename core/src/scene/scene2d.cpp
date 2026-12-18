#include "scene2d.hpp"
#include <stdexcept>
#include <utility>

namespace heartCore {
	Scene2d::Scene2d(graphics::API::Window* window)
		: m_window(window),
		m_shader(std::make_shared<graphics::API::Shader>("src/shader/basic.vert", "src/shader/basic.frag")),
		m_sceneLayer(m_shader)
	{}

	void Scene2d::onEnter() {}
	void Scene2d::onExit() {}

	Scene2d::EntityId Scene2d::addObject(std::shared_ptr<Entity2d> entity) {
		if (!entity) // TODO add to log
			throw std::invalid_argument("Scene2d requires an entity");
		const EntityId id = m_nextEntityId++;
		m_objects.emplace(id, std::move(entity));
		return id;
	}

	Scene2d::EntityId Scene2d::createEntity(
		std::shared_ptr<graphics::API::StaticSprite> visual,
		std::shared_ptr<physics::ColideBox2d> hitBox) {
		if (!visual || !hitBox) // todo add to log
			throw std::invalid_argument("Scene2d requires a visual and a hitbox");
		return addObject(std::make_shared<Entity2d>(std::move(visual), std::move(hitBox)));
	}

	std::shared_ptr<Entity2d> Scene2d::getEntity(EntityId id) const {
		const auto it = m_objects.find(id);
		return it == m_objects.end() ? nullptr : it->second;
	}

	bool Scene2d::destroyEntity(EntityId id) {
		return m_objects.erase(id) != 0;
	}
}
