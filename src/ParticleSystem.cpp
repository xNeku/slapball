#include "ParticleSystem.h"
#include <cstdlib>
#include <cmath>

static float rrand(float lo, float hi) {
    return lo + (float)rand() / RAND_MAX * (hi - lo);
}

ParticleSystem::ParticleSystem() : m_next(0), m_shake({0,0}), m_shakeMag(0), m_shakeTimer(0) {
    for (auto& s : m_sparks) s.alive = false;
}

void ParticleSystem::emit(float x, float y, int count, Color c, float speed) {
    for (int i = 0; i < count; ++i) {
        Spark& s  = m_sparks[m_next % MAX_SPARKS];
        m_next++;
        float a   = rrand(0, 2*PI);
        float spd = rrand(speed * 0.3f, speed);
        s.x = x; s.y = y;
        s.vx = cosf(a) * spd;
        s.vy = sinf(a) * spd - rrand(0, 120);
        s.life = s.maxLife = rrand(0.3f, 0.7f);
        s.radius = rrand(3, 7);
        s.r = c.r; s.g = c.g; s.b = c.b;
        s.alive = true;
    }
}

void ParticleSystem::emitBurst(float x, float y, int count, Color c) {
    emit(x, y, count, c, 600.0f);
    // Evenly-distributed ring for a pop effect
    for (int i = 0; i < count / 2; ++i) {
        Spark& s = m_sparks[m_next % MAX_SPARKS];
        m_next++;
        float a  = (float)i / (count / 2) * 2 * PI;
        s.x = x; s.y = y;
        s.vx = cosf(a) * 420.0f;
        s.vy = sinf(a) * 420.0f;
        s.life = s.maxLife = 0.5f;
        s.radius = rrand(4, 10);
        s.r = c.r; s.g = c.g; s.b = c.b;
        s.alive = true;
    }
}

void ParticleSystem::screenShake(float strength) {
    m_shakeMag   = strength;
    m_shakeTimer = 0.35f;
}

void ParticleSystem::update(float dt) {
    for (auto& s : m_sparks) {
        if (!s.alive) continue;
        s.life -= dt;
        if (s.life <= 0) { s.alive = false; continue; }
        s.vx *= 0.90f;
        s.vy  = s.vy * 0.90f + GRAVITY * dt * 0.4f;
        s.x  += s.vx * dt;
        s.y  += s.vy * dt;
    }
    if (m_shakeTimer > 0) {
        m_shakeTimer -= dt;
        float mag = m_shakeMag * (m_shakeTimer / 0.35f);
        m_shake = { rrand(-mag, mag), rrand(-mag, mag) };
    } else {
        m_shake = {0, 0};
    }
}

void ParticleSystem::draw() const {
    for (const auto& s : m_sparks) {
        if (!s.alive) continue;
        float alpha = s.life / s.maxLife;
        uint8_t a = (uint8_t)(alpha * 230);
        DrawCircle((int)s.x, (int)s.y, s.radius * alpha, {s.r, s.g, s.b, a});
    }
}
