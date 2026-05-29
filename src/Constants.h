#pragma once
#include "raylib.h"

constexpr int   SCREEN_W     = 1200;
constexpr int   SCREEN_H     = 700;
constexpr int   TARGET_FPS   = 60;

constexpr float GROUND_Y     = 630.0f;
constexpr float COURT_LEFT   =  30.0f;
constexpr float COURT_RIGHT  = SCREEN_W - 30.0f;
constexpr float NET_X        = SCREEN_W / 2.0f;
constexpr float NET_TOP_Y    = 330.0f;
constexpr float NET_W        = 14.0f;

constexpr float GRAVITY          = 1200.0f;
constexpr float BALL_RADIUS      = 22.0f;
constexpr float BALL_RESTITUTION = 0.62f;
constexpr float BALL_FRICTION    = 0.980f;

constexpr float BODY_R       = 26.0f;
constexpr float HEAD_R       = 20.0f;

constexpr float MOVE_SPEED   = 360.0f;
constexpr float JUMP_VY      = -720.0f;

// Verlet limb segment lengths
constexpr float ARM_LEN_UP   = 28.0f;
constexpr float ARM_LEN_LO   = 26.0f;
constexpr float LEG_LEN_UP   = 30.0f;
constexpr float LEG_LEN_LO   = 28.0f;

constexpr float ARM_SWING_VEL = 1100.0f;
constexpr float LEG_KICK_VEL  =  900.0f;
constexpr float LIMB_COOLDOWN =   0.38f;

constexpr float SPIN_ACCEL    =  10.0f;
constexpr float MAX_SPIN      =  16.0f;

// Ball feels lighter than the player
constexpr float BALL_GRAVITY_MULT = 0.48f;

constexpr int   POINTS_TO_WIN = 11;
constexpr int   MAX_TOUCHES   = 3;

#ifndef CYAN
#define CYAN Color{0, 255, 255, 255}
#endif
