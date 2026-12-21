#pragma once
#include <sol/sol.hpp>
#include <string>

namespace heartCore {
class Scene2d;

class LuaScriptSystem {
public:
    sol::state lua;

    void Init(Scene2d& scene);
    bool RunFile(const std::string& path);
};
}
