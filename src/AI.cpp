#include "AI.h"
#include <cmath>
#include <cstdlib>
#include <algorithm>

// Simple linear extrapolation ~0.4s ahead
float AI::predictBallX(const Ball& ball, float dt) const {
    float vx = ball.velX(dt > 0 ? dt : 0.016f);
    return ball.x + vx * 0.4f;
}

bool AI::ballOnMySide(const Ball& ball, const Character& bot) const {
    if (bot.side == -1) return ball.x < NET_X;
    else                return ball.x > NET_X;
}

void AI::update(Character& bot, const Ball& ball, float dt) {
    reactionTimer -= dt;

    if (reactionTimer > 0) {
        bot.stopMove();
        return;
    }

    float targetX = predictBallX(ball, dt);

    // Add human-like error scaled by difficulty
    float error = (1.0f - difficulty) * 120.0f;
    targetX += ((float)rand() / RAND_MAX * 2 - 1) * error;

    bool  ballMine = ballOnMySide(ball, bot);
    float ballVY   = ball.velY(dt > 0 ? dt : 0.016f);

    float idealX = ballMine
        ? targetX
        : (bot.side == -1 ? SCREEN_W * 0.25f : SCREEN_W * 0.75f);

    float dx = idealX - bot.bodyX;

    if (fabsf(dx) > 18) {
        if (dx < 0) bot.moveLeft();
        else        bot.moveRight();
    } else {
        bot.stopMove();
    }

    bool ballDescending = ballVY > 0;
    bool ballNearby = fabsf(ball.x - bot.bodyX) < 120
                   && ball.y > bot.bodyY - 150
                   && ball.y < bot.bodyY + 50;

    if (ballMine && ballDescending && ballNearby && bot.onGround)
        bot.jump();

    if (ballMine) {
        float dist = sqrtf((ball.x - bot.bodyX)*(ball.x - bot.bodyX) +
                           (ball.y - bot.bodyY)*(ball.y - bot.bodyY));

        if (dist < BODY_R + ARM_LEN_UP + ARM_LEN_LO + BALL_RADIUS + 15) {
            if (bot.onGround) bot.jump();
            reactionTimer = (float)rand() / RAND_MAX * 0.12f + 0.04f;
        }
    }

    if (reactionTimer <= 0)
        reactionTimer = (1.0f - difficulty) * 0.12f + 0.02f;
}
