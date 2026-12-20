#include "luascriptsystem.hpp"
#include "../scene/scene2d.hpp"
#include "../logger/logger.hpp"
#include <cmath>
#include <stdexcept>
#include <tuple>

namespace heartCore {
namespace {
// Resolve on every call so a destroyed entity cannot be accessed from Lua.
struct LuaEntity {
    Scene2d* scene;
    Scene2d::EntityId id;

    std::shared_ptr<Entity2d> resolve() const {
        auto entity = scene->getEntity(id);
        if (!entity) throw std::runtime_error("Entity has been destroyed");
        return entity;
    }

    void setPosition(float x, float y) {
        if (!std::isfinite(x) || !std::isfinite(y))
            throw std::invalid_argument("Expected finite coordinates");
        auto& position = resolve()->getPosition();
        position.x = x;
        position.y = y;
    }

    std::tuple<float, float> getPosition() const {
        const auto& position = resolve()->getPosition();
        return {position.x, position.y};
    }

    bool destroy() { return scene->destroyEntity(id); }
};
}

void LuaScriptSystem::Init(Scene2d& scene) {
    lua.open_libraries(sol::lib::base, sol::lib::math,
                       sol::lib::string, sol::lib::table);

    lua.new_usertype<LuaEntity>("Entity", sol::no_constructor,
        "SetPosition", &LuaEntity::setPosition,
        "GetPosition", &LuaEntity::getPosition,
        "Destroy", &LuaEntity::destroy);

    auto api = lua.create_named_table("Scene");
    api.set_function("CreateEntity", [&scene](float x, float y, float width, float height) {
        if (!std::isfinite(x) || !std::isfinite(y) ||
            !std::isfinite(width) || !std::isfinite(height) ||
            width <= 0 || height <= 0)
            LOG_ERROR("Expected finite coordinates and positive size");

        auto visual = std::make_shared<graphics::API::StaticSprite>(
            maths::vec2(x, y), maths::vec2(width, height), maths::vec4(1, 1, 1, 1));

        auto box = std::make_shared<physics::ColideBox2d>(
            visual->position, visual->size, 1.0f, 5.0f);
        return LuaEntity{&scene, scene.createEntity(std::move(visual), std::move(box))};
    });
}

bool LuaScriptSystem::RunFile(const std::string& path) {
    auto result = lua.safe_script_file(path, sol::script_pass_on_error);
    if (!result.valid()) {
        sol::error error = result;
        LOG_ERROR(error.what());
        return false;
    }
    return true;
}
}
