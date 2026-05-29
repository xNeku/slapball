#pragma once
#include <vector>
#include <cmath>

// Verlet point. Velocity is implicit: vel = pos - prev_pos.
struct VPoint {
    float x, y;
    float px, py;   // previous position
    float radius;
    bool  pinned;   // if true, skip integration (driven externally)

    VPoint() : x(0),y(0),px(0),py(0),radius(4),pinned(false) {}
    VPoint(float x, float y, float r=4)
        : x(x), y(y), px(x), py(y), radius(r), pinned(false) {}

    void integrate(float dt, float grav) {
        if (pinned) return;
        // Verlet integration with air damping
        float vx = (x - px) * 0.93f;
        float vy = (y - py) * 0.93f;
        px = x; py = y;
        x += vx;
        y += vy + grav * dt * dt;
    }

    void impulse(float vx, float vy, float dt) {
        px -= vx * dt;
        py -= vy * dt;
    }

    float velX(float dt) const { return (x - px) / dt; }
    float velY(float dt) const { return (y - py) / dt; }
};

// Distance constraint solved via Jakobsen relaxation.
struct VConstraint {
    int   a, b;
    float rest;
    float stiffness;  // 0–1

    VConstraint(int a, int b, float rest, float stiff=0.9f)
        : a(a), b(b), rest(rest), stiffness(stiff) {}

    void satisfy(std::vector<VPoint>& pts) const {
        VPoint& pa = pts[a];
        VPoint& pb = pts[b];
        float dx   = pb.x - pa.x;
        float dy   = pb.y - pa.y;
        float dist = sqrtf(dx*dx + dy*dy) + 0.0001f;
        float diff = (dist - rest) / dist * stiffness * 0.5f;
        float ox   = dx * diff;
        float oy   = dy * diff;
        if (!pa.pinned) { pa.x += ox; pa.y += oy; }
        if (!pb.pinned) { pb.x -= ox; pb.y -= oy; }
    }
};
