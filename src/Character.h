#pragma once
#include "raylib.h"
#include "VerletBody.h"
#include "Constants.h"
#include <vector>
#include <array>

// Skeleton point indices
enum PIdx {
    P_BODY   = 0,   // torso — pinned, driven by semi-implicit Euler body
    P_HEAD   = 1,
    P_LSHO   = 2,
    P_LELBOW = 3,
    P_LHAND  = 4,
    P_RSHO   = 5,
    P_RELBOW = 6,
    P_RHAND  = 7,
    P_LHIP   = 8,
    P_LKNEE  = 9,
    P_LFOOT  = 10,
    P_RHIP   = 11,
    P_RKNEE  = 12,
    P_RFOOT  = 13,
    P_COUNT  = 14
};

struct Character {
    std::vector<VPoint>      pts;
    std::vector<VConstraint> cons;

    // Body driven by semi-implicit Euler for direct control feel
    float bodyX, bodyY;
    float velX,  velY;
    bool  onGround;
    int   side;       // -1 = left side, +1 = right side

    float armCooldown[2];
    float legCooldown[2];

    float bodyAngle;
    float bodyAngVel;

    Color bodyColor;
    Color limbColor;
    bool  facingRight;

    float lastHitTimer;  // anti-double-hit timer

    void init(float x, float y, int side, Color bc, Color lc);
    void update(float dt);
    void draw() const;

    void moveLeft();
    void moveRight();
    void stopMove();
    void jump();

    Vector2 handPos(int which) const;
    Vector2 footPos(int which) const;
    float   handRadius() const { return 10.0f; }
    float   footRadius() const { return 9.0f;  }

    bool canHit() const { return lastHitTimer > 0.25f; }
    void registerHit()  { lastHitTimer = 0.0f; }

private:
    void buildSkeleton(float x, float y);
    void syncBodyPin();
    void constrainToHalfCourt();
    void groundCollision();
};
