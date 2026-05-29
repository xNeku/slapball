#pragma once
#include "Character.h"
#include "Ball.h"

enum class AIState { IDLE, POSITION, JUMP, ATTACK };

struct AI {
    AIState state         = AIState::IDLE;
    float   reactionTimer = 0.0f;  // simulated reaction delay (~0.1–0.2s)
    float   difficulty    = 0.72f; // 0 = easy, 1 = perfect

    void update(Character& bot, const Ball& ball, float dt);

private:
    float predictBallX(const Ball& ball, float dt) const;
    bool  ballOnMySide(const Ball& ball, const Character& bot) const;
};
