#include "Character.h"
#include <algorithm>
#include <cmath>

void Character::buildSkeleton(float x, float y) {
    pts.resize(P_COUNT);
    pts[P_BODY]   = VPoint(x,              y,             BODY_R);
    pts[P_HEAD]   = VPoint(x,              y - BODY_R - HEAD_R - 4, HEAD_R);
    pts[P_LSHO]   = VPoint(x - BODY_R,     y - BODY_R*0.3f, 6);
    pts[P_LELBOW] = VPoint(x - BODY_R - ARM_LEN_UP,   y,         5);
    pts[P_LHAND]  = VPoint(x - BODY_R - ARM_LEN_UP - ARM_LEN_LO, y + 8, 8);
    pts[P_RSHO]   = VPoint(x + BODY_R,     y - BODY_R*0.3f, 6);
    pts[P_RELBOW] = VPoint(x + BODY_R + ARM_LEN_UP,   y,         5);
    pts[P_RHAND]  = VPoint(x + BODY_R + ARM_LEN_UP + ARM_LEN_LO, y + 8, 8);
    pts[P_LHIP]   = VPoint(x - BODY_R*0.5f, y + BODY_R,     6);
    pts[P_LKNEE]  = VPoint(x - BODY_R*0.5f, y + BODY_R + LEG_LEN_UP, 5);
    pts[P_LFOOT]  = VPoint(x - BODY_R*0.5f, y + BODY_R + LEG_LEN_UP + LEG_LEN_LO, 9);
    pts[P_RHIP]   = VPoint(x + BODY_R*0.5f, y + BODY_R,     6);
    pts[P_RKNEE]  = VPoint(x + BODY_R*0.5f, y + BODY_R + LEG_LEN_UP, 5);
    pts[P_RFOOT]  = VPoint(x + BODY_R*0.5f, y + BODY_R + LEG_LEN_UP + LEG_LEN_LO, 9);

    // Anchor points driven by body transform
    pts[P_BODY].pinned  = true;
    pts[P_HEAD].pinned  = true;
    pts[P_LSHO].pinned  = true;
    pts[P_RSHO].pinned  = true;
    pts[P_LHIP].pinned  = true;
    pts[P_RHIP].pinned  = true;

    cons.clear();
    cons.push_back({P_BODY,   P_HEAD,   BODY_R + HEAD_R + 4,  0.85f});
    cons.push_back({P_LSHO,   P_LELBOW, ARM_LEN_UP, 0.8f});
    cons.push_back({P_LELBOW, P_LHAND,  ARM_LEN_LO, 0.8f});
    cons.push_back({P_RSHO,   P_RELBOW, ARM_LEN_UP, 0.8f});
    cons.push_back({P_RELBOW, P_RHAND,  ARM_LEN_LO, 0.8f});
    cons.push_back({P_LHIP,   P_LKNEE,  LEG_LEN_UP, 0.75f});
    cons.push_back({P_LKNEE,  P_LFOOT,  LEG_LEN_LO, 0.75f});
    cons.push_back({P_RHIP,   P_RKNEE,  LEG_LEN_UP, 0.75f});
    cons.push_back({P_RKNEE,  P_RFOOT,  LEG_LEN_LO, 0.75f});
    // Elbow stabilizers — prevent arms from wrapping around the torso
    cons.push_back({P_BODY, P_LELBOW, BODY_R + ARM_LEN_UP + 10, 0.15f});
    cons.push_back({P_BODY, P_RELBOW, BODY_R + ARM_LEN_UP + 10, 0.15f});
}

void Character::init(float x, float y, int s, Color bc, Color lc) {
    side       = s;
    bodyColor  = bc;
    limbColor  = lc;
    bodyX      = x;
    bodyY      = y;
    velX       = 0; velY = 0;
    onGround   = false;
    bodyAngle  = 0.0f;
    bodyAngVel = 0.0f;
    facingRight = (s == -1);
    armCooldown[0] = armCooldown[1] = 0;
    legCooldown[0] = legCooldown[1] = 0;
    lastHitTimer   = 1.0f;
    buildSkeleton(x, y);
}

void Character::syncBodyPin() {
    // Rest-pose offsets for each anchored point, rotated by bodyAngle
    struct { int idx; float ox, oy; } pins[] = {
        { P_BODY,  0,               0              },
        { P_HEAD,  0,              -(BODY_R + HEAD_R + 4) },
        { P_LSHO, -BODY_R,         -BODY_R * 0.3f  },
        { P_RSHO,  BODY_R,         -BODY_R * 0.3f  },
        { P_LHIP, -BODY_R * 0.5f,  BODY_R          },
        { P_RHIP,  BODY_R * 0.5f,  BODY_R          },
    };
    float cosA = cosf(bodyAngle);
    float sinA = sinf(bodyAngle);
    for (auto& p : pins) {
        pts[p.idx].x = bodyX + p.ox * cosA - p.oy * sinA;
        pts[p.idx].y = bodyY + p.ox * sinA + p.oy * cosA;
    }
}

void Character::groundCollision() {
    float groundLimit = GROUND_Y - BODY_R;
    if (bodyY >= groundLimit) {
        bodyY    = groundLimit;
        velY     = 0;
        onGround = true;
    } else {
        onGround = false;
    }

    for (int i : {P_LFOOT, P_RFOOT}) {
        if (pts[i].y > GROUND_Y - pts[i].radius) {
            float dy = pts[i].y - pts[i].py;
            pts[i].y  = GROUND_Y - pts[i].radius;
            pts[i].py = pts[i].y + dy * 0.3f;
            pts[i].px = pts[i].px + (pts[i].x - pts[i].px) * 0.7f;
        }
    }
    for (int i : {P_LHAND, P_RHAND}) {
        if (pts[i].y > GROUND_Y - pts[i].radius)
            pts[i].y = GROUND_Y - pts[i].radius;
    }
}

void Character::constrainToHalfCourt() {
    float halfLeft  = (side == -1) ? COURT_LEFT  : NET_X + NET_W/2 + BODY_R;
    float halfRight = (side == -1) ? NET_X - NET_W/2 - BODY_R : COURT_RIGHT;
    bodyX = std::max(halfLeft, std::min(halfRight, bodyX));
}

void Character::update(float dt) {
    armCooldown[0] = std::max(0.0f, armCooldown[0] - dt);
    armCooldown[1] = std::max(0.0f, armCooldown[1] - dt);
    legCooldown[0] = std::max(0.0f, legCooldown[0] - dt);
    legCooldown[1] = std::max(0.0f, legCooldown[1] - dt);
    lastHitTimer  += dt;

    // Semi-implicit Euler for body
    velY += GRAVITY * dt;
    bodyX += velX * dt;
    bodyY += velY * dt;

    groundCollision();
    constrainToHalfCourt();

    bodyAngle  = 0.0f;
    bodyAngVel = 0.0f;

    if (velX >  20.0f) facingRight = true;
    if (velX < -20.0f) facingRight = false;

    syncBodyPin();

    // Verlet integration for free limb points
    for (auto& p : pts) p.integrate(dt, GRAVITY * 0.5f);

    // Jakobsen constraint relaxation
    for (int iter = 0; iter < 6; ++iter)
        for (auto& c : cons) c.satisfy(pts);

    // Re-pin anchors after constraint solve
    syncBodyPin();

    for (auto& p : pts) {
        if (p.pinned) continue;
        if (p.x < COURT_LEFT + p.radius)  p.x = COURT_LEFT + p.radius;
        if (p.x > COURT_RIGHT - p.radius) p.x = COURT_RIGHT - p.radius;
    }
}

void Character::draw() const {
    auto drawLimb = [&](int a, int b) {
        DrawLineEx(
            {pts[a].x, pts[a].y},
            {pts[b].x, pts[b].y},
            7.0f, limbColor);
        DrawCircle((int)pts[b].x, (int)pts[b].y, pts[b].radius + 1, limbColor);
    };
    drawLimb(P_LHIP,  P_LKNEE);
    drawLimb(P_LKNEE, P_LFOOT);
    drawLimb(P_RHIP,  P_RKNEE);
    drawLimb(P_RKNEE, P_RFOOT);

    DrawCircle((int)bodyX, (int)bodyY, BODY_R + 2, {bodyColor.r, bodyColor.g, bodyColor.b, 60});
    DrawCircle((int)bodyX, (int)bodyY, BODY_R, bodyColor);

    drawLimb(P_LSHO,   P_LELBOW);
    drawLimb(P_LELBOW, P_LHAND);
    drawLimb(P_RSHO,   P_RELBOW);
    drawLimb(P_RELBOW, P_RHAND);

    DrawCircle((int)pts[P_HEAD].x + 2, (int)pts[P_HEAD].y + 2, HEAD_R, {0,0,0,60});
    DrawCircle((int)pts[P_HEAD].x, (int)pts[P_HEAD].y, HEAD_R, bodyColor);

    float eyeDir = facingRight ? 1.0f : -1.0f;
    float ex = pts[P_HEAD].x + eyeDir * 6;
    float ey = pts[P_HEAD].y - 3;
    DrawCircle((int)ex, (int)ey, 4, WHITE);
    DrawCircle((int)(ex + eyeDir*2), (int)ey, 2, {20,20,20,255});
    DrawCircleV({pts[P_HEAD].x + eyeDir*4, pts[P_HEAD].y + 7}, 3, WHITE);

    // Glow when hit is available
    for (int i = 0; i < 2; ++i) {
        int pi = (i == 0) ? P_LHAND : P_RHAND;
        if (armCooldown[i] <= 0.0f) {
            DrawCircle((int)pts[pi].x, (int)pts[pi].y,
                       pts[pi].radius + 5, {255,255,100,50});
        }
    }
}

void Character::moveLeft() {
    velX = -MOVE_SPEED;
    facingRight = false;
}
void Character::moveRight() {
    velX = MOVE_SPEED;
    facingRight = true;
}
void Character::stopMove() {
    velX *= 0.55f;
}
void Character::jump() {
    if (onGround) velY = JUMP_VY;
}

Vector2 Character::handPos(int which) const {
    int idx = (which == 0) ? P_LHAND : P_RHAND;
    return {pts[idx].x, pts[idx].y};
}
Vector2 Character::footPos(int which) const {
    int idx = (which == 0) ? P_LFOOT : P_RFOOT;
    return {pts[idx].x, pts[idx].y};
}
