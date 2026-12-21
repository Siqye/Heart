#include "luaentity.hpp"

namespace heartCore {

    std::shared_ptr<Entity2d> LuaEntity::resolve() const {
        auto entity = scene->getEntity(id);
        if (!entity) LOG_ERROR("Entity has been destroyed");
        return entity;
    }

    void LuaEntity::setPosition(float x, float y) {
        if (!std::isfinite(x) || !std::isfinite(y))
            LOG_ERROR("Expected finite coordinates");
        auto& position = resolve()->getPosition();
        position.x = x;
        position.y = y;
    }

    void LuaEntity::setSpeed(float x, float y) {
        if (!std::isfinite(x) || !std::isfinite(y))
            LOG_ERROR("Expected finite coordinates");
        resolve()->setSpeed(maths::vec2(x, y));
    }

    void LuaEntity::setMaxSpeed(float speed) {
        if (!std::isfinite(speed))
            LOG_ERROR("Expected finite coordinates");
        resolve()->setMaxSpeed(speed);
    }

    void LuaEntity::setWeight(float weight) {
        if (!std::isfinite(weight))
            LOG_ERROR("Expected finite coordinates");
        resolve()->setWeight(weight);
    }

    void LuaEntity::impulse(float x, float y, float power) {
        if (!std::isfinite(x) || !std::isfinite(y) || std::isfinite(power))
            LOG_ERROR("Expected finite coordinates");
        resolve()->impulse(maths::vec2(x, y), power);
    }

    std::tuple<float, float> LuaEntity::getPosition() const {
        const auto& position = resolve()->getPosition();
        return { position.x, position.y };
    }

    bool LuaEntity::destroy() { 
        return scene->destroyEntity(id); 
    }


    LuaEntity LuaEntity::CreateEntityPos(Scene2d* scene, float x, float y, float width, float height) {
        if (!std::isfinite(x) || !std::isfinite(y) ||
            !std::isfinite(width) || !std::isfinite(height) ||
            width <= 0 || height <= 0)
            LOG_ERROR("Expected finite coordinates and positive size");

        auto visual = std::make_shared<graphics::API::Sprite>(
            x, y, width, height, maths::vec4(1, 1, 1, 1));

        auto box = std::make_shared<physics::ColideBox2d>(
            visual->position, visual->size, 1.0f, 5.0f);
        return LuaEntity(scene, scene->createEntity(std::move(visual), std::move(box)));
    }

    LuaEntity LuaEntity::CreateEntityColor(Scene2d* scene, float x, float y, float width, float height, float r, float g, float b, float a) {
        if (!std::isfinite(x) || !std::isfinite(y) ||
            !std::isfinite(width) || !std::isfinite(height) ||
            width <= 0 || height <= 0)
            LOG_ERROR("Expected finite coordinates and positive size");

        auto visual = std::make_shared<graphics::API::Sprite>(
            x, y, width, height, maths::vec4(r, g, b, a));

        auto box = std::make_shared<physics::ColideBox2d>(
            visual->position, visual->size, 1.0f, 5.0f);
        return LuaEntity{ scene, scene->createEntity(std::move(visual), std::move(box)) };
    }

    LuaEntity LuaEntity::CreateEntityTexture(Scene2d* scene, float x, float y, float width, float height, const char* filePath) {
        if (!std::isfinite(x) || !std::isfinite(y) ||
            !std::isfinite(width) || !std::isfinite(height) ||
            width <= 0 || height <= 0)
            LOG_ERROR("Expected finite coordinates and positive size");

        auto texture = std::make_shared<graphics::Texture>(filePath);

        auto visual = std::make_shared<graphics::API::Sprite>(
            x, y, width, height, texture);

        auto box = std::make_shared<physics::ColideBox2d>(
            visual->position, visual->size, 1.0f, 5.0f);
        return LuaEntity{ scene, scene->createEntity(std::move(visual), std::move(box)) };
    }
}