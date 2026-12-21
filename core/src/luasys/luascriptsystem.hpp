#pragma once
#include <sol/sol.hpp>
#include <string>
#include <unordered_map>
#include "../scene/scene2d.hpp"
#include "../scene/scenefactory.hpp"

namespace heartCore {

    class LuaScriptSystem {
    private:
        std::unordered_map<SceneType, sol::protected_function> m_onEnter;
        std::unordered_map<SceneType, sol::protected_function> m_onExit;
    public:
        sol::state lua;

        void Init(Scene2d& scene);
        bool RunFile(const std::string& path);
    };
}