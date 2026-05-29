#pragma once
#include "raylib.h"
#include "Constants.h"

struct Ball {
    float x, y;
    float px, py;   // previous position (Verlet)
    float spin;     // visual rotation
    bool  active;

    void init();
    void serve(float fromX, bool toRight);
    void update(float dt);
    void draw(float t) const;

    float velX(float dt) const { return (x - px) / dt; }
    float velY(float dt) const { return (y - py) / dt; }
    void  addImpulse(float vx, float vy, float dt);
    void  setVelocity(float vx, float vy, float dt);
};
