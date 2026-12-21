#pragma once
#include "../../scene/scene2d.hpp"
#include "../../graphics/API/sprite.hpp"

namespace heartCore {

    struct LuaEntity {
        Scene2d* scene;
        Scene2d::EntityId id;

        std::shared_ptr<Entity2d> resolve() const;

        void setPosition(float x, float y);
        void setSpeed(float x, float y);
        void setMaxSpeed(float speed);
        void setWeight(float weight);
        void impulse(float x, float y, float power);

        std::tuple<float, float> getPosition() const;

        static LuaEntity CreateEntityPos(Scene2d* scene, float x, float y, float width, float height);
        static LuaEntity CreateEntityColor(Scene2d* scene, float x, float y, float width, float height, float r, float g, float b, float a);
        static LuaEntity CreateEntityTexture(Scene2d* scene, float x, float y, float width, float height, const char* filePath);


        bool destroy();
    };
}
