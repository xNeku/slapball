#pragma once
#include "raylib.h"
#include "Constants.h"
#include <vector>
#include <cstdint>

constexpr int MAX_SPARKS = 1200;

struct Spark {
    float x, y, vx, vy;
    float life, maxLife;
    float radius;
    uint8_t r, g, b;
    bool  alive;
};

class ParticleSystem {
public:
    ParticleSystem();
    void emit(float x, float y, int count, Color c, float speed = 350.0f);
    void emitBurst(float x, float y, int count, Color c);
    void update(float dt);
    void draw() const;
    void screenShake(float strength);
    Vector2 shakeOffset() const { return m_shake; }

private:
    Spark   m_sparks[MAX_SPARKS];
    int     m_next;
    Vector2 m_shake;
    float   m_shakeMag;
    float   m_shakeTimer;
};
