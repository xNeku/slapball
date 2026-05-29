#include "Ball.h"
#include <cmath>
#include <cstdlib>

void Ball::init() {
    x = SCREEN_W / 2.0f;
    y = GROUND_Y - 200.0f;
    px = x; py = y;
    spin   = 0.0f;
    active = true;
}

void Ball::serve(float fromX, bool toRight) {
    x = fromX;
    y = GROUND_Y - 120.0f;
    float dt = 1.0f / TARGET_FPS;
    float vx = toRight ? 320.0f : -320.0f;
    float vy = -620.0f;
    px = x - vx * dt;
    py = y - vy * dt;
    active = true;
}

void Ball::addImpulse(float vx, float vy, float dt) {
    px -= vx * dt;
    py -= vy * dt;
}

void Ball::setVelocity(float vx, float vy, float dt) {
    px = x - vx * dt;
    py = y - vy * dt;
}

void Ball::update(float dt) {
    if (!active) return;

    // Verlet integration
    float vx = (x - px) * 0.995f;
    float vy = (y - py) * 0.995f;
    px = x; py = y;
    x += vx;
    y += vy + GRAVITY * BALL_GRAVITY_MULT * dt * dt;

    float dt2 = dt > 0 ? dt : 0.016f;
    spin += velX(dt2) * dt * 0.06f;

    if (y + BALL_RADIUS > GROUND_Y) {
        y = GROUND_Y - BALL_RADIUS;
        float curVY = py - y;
        float curVX = px - x;
        py = y + curVY * BALL_RESTITUTION;
        px = x + curVX * BALL_FRICTION;
    }

    if (x - BALL_RADIUS < COURT_LEFT) {
        x = COURT_LEFT + BALL_RADIUS;
        px = x + (px - x) * BALL_RESTITUTION;
    }
    if (x + BALL_RADIUS > COURT_RIGHT) {
        x = COURT_RIGHT - BALL_RADIUS;
        px = x + (px - x) * BALL_RESTITUTION;
    }

    // Net collision
    float netL = NET_X - NET_W / 2.0f;
    float netR = NET_X + NET_W / 2.0f;
    if (x + BALL_RADIUS > netL && x - BALL_RADIUS < netR && y + BALL_RADIUS > NET_TOP_Y) {
        if (px < netL) {
            x = netL - BALL_RADIUS;
            px = x + (px - x) * 0.6f;
        } else {
            x = netR + BALL_RADIUS;
            px = x + (px - x) * 0.6f;
        }
        if (py < NET_TOP_Y && y > NET_TOP_Y - BALL_RADIUS) {
            y = NET_TOP_Y - BALL_RADIUS;
            py = y + (py - y) * 0.5f;
        }
    }

    if (y - BALL_RADIUS < 0) {
        y = BALL_RADIUS;
        py = y + (py - y) * 0.7f;
    }
}

void Ball::draw(float t) const {
    if (!active) return;

    float shadowY = GROUND_Y + 4;
    float shadowR = BALL_RADIUS * 0.8f * (1.0f - (GROUND_Y - y) / SCREEN_H);
    if (shadowR > 2) DrawEllipse((int)x, (int)shadowY, (int)shadowR, 5, {0,0,0,50});

    DrawCircle((int)x, (int)y, (int)(BALL_RADIUS + 8), {255,240,50,30});
    DrawCircle((int)x, (int)y, (int)(BALL_RADIUS + 4), {255,220,30,60});
    DrawCircle((int)x, (int)y, (int)BALL_RADIUS, {255, 230, 40, 255});

    // Volleyball seam lines, rotating with spin
    for (int i = 0; i < 2; ++i) {
        float a = spin + i * (PI / 2.0f);
        float rx = cosf(a) * BALL_RADIUS;
        float ry = sinf(a) * BALL_RADIUS;
        DrawLine((int)(x - rx), (int)(y - ry), (int)(x + rx), (int)(y + ry),
                 {200, 180, 0, 180});
    }
    DrawCircle((int)(x - BALL_RADIUS*0.3f), (int)(y - BALL_RADIUS*0.3f), 5, {255,255,255,180});
}
