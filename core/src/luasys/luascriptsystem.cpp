#include "luascriptsystem.hpp"
#include "../logger/logger.hpp"
#include "luastructs/luaentity.hpp"
#include "luastructs/luainput.hpp"
#include <cmath>
#include <tuple>


namespace heartCore {

    void LuaScriptSystem::Init(Scene2d& scene) {
        lua.open_libraries(sol::lib::base, sol::lib::math,
                           sol::lib::string, sol::lib::table);

        lua.new_usertype<LuaEntity>("Entity", sol::no_constructor,
            "SetPosition", &LuaEntity::setPosition,
            "GetPosition", &LuaEntity::getPosition,
            "Destroy", &LuaEntity::destroy,
            "SetSpeed", &LuaEntity::setSpeed,
            "SetWeight", &LuaEntity::setWeight,
            "SetMaxSpeed", &LuaEntity::setMaxSpeed
        );

        const LuaInput input(scene.getWindow());
        auto inputApi = lua.create_named_table("Input");
        inputApi.set_function("isKeyPressed",
            [input](int keycode) { return input.isKeyPressed(keycode); });
        inputApi.set_function("isMouseButtonPressed",
            [input](int button) { return input.isMouseButtonPressed(button); });
        inputApi.set_function("getMousePosition", [input]() { return input.getMousePosition(); });

        auto api = lua.create_named_table("Scene");
        lua.new_enum("SceneType",
            "Menu", SceneType::Menu,
            "Game", SceneType::Game,
            "Pause", SceneType::Pause
        );

        api.set_function("onEnter", [this](SceneType type, sol::protected_function fn) {
            m_onEnter.insert_or_assign(type, std::move(fn));
        });

        api.set_function("onExit", [this](SceneType type, sol::protected_function fn) {
            m_onEnter.insert_or_assign(type, std::move(fn));
        });

        Scene2d* scenePtr = &scene;
        api.set_function("CreateEntity", sol::overload( 
            [scenePtr](float x, float y, float width, float height)
            { return LuaEntity::CreateEntityPos(scenePtr, x, y, width, height); },
            [scenePtr](float x, float y, float width, float height, float r, float g, float b, float a)
            { return LuaEntity::CreateEntityColor(scenePtr, x, y, width, height, r, g, b, a); },
            [scenePtr](float x, float y, float width, float height, const char* filePath)
            { return LuaEntity::CreateEntityTexture(scenePtr, x, y, width, height, filePath); }
        ));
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
