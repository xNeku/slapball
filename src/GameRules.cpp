#include "GameRules.h"
#include <algorithm>

bool GameRules::registerTouch(int playerIdx) {
    if (playerIdx == lastToucher) return false;  // double touch = fault

    int side = (playerIdx == 0) ? 0 : 1;
    if (side == 0) touchesLeft++;
    else           touchesRight++;

    if (side == 0 && touchesLeft  > MAX_TOUCHES) return false;
    if (side == 1 && touchesRight > MAX_TOUCHES) return false;

    lastToucher = playerIdx;
    return true;
}

void GameRules::ballCrossedNet(bool toRightSide) {
    if (toRightSide) touchesLeft  = 0;
    else             touchesRight = 0;
    lastToucher = -1;
}

PointSide GameRules::ballLanded(bool onLeftSide) {
    PointSide winner = onLeftSide ? PointSide::RIGHT : PointSide::LEFT;
    awardPoint(winner);
    return winner;
}

void GameRules::awardPoint(PointSide w) {
    if (w == PointSide::LEFT) scoreLeft++;
    else                      scoreRight++;

    serveSide   = (w == PointSide::LEFT) ? 0 : 1;
    touchesLeft = touchesRight = 0;
    lastToucher = -1;

    if (scoreLeft >= POINTS_TO_WIN || scoreRight >= POINTS_TO_WIN) {
        gameOver = true;
        winner   = (scoreLeft >= POINTS_TO_WIN) ? 0 : 1;
    }
}

void GameRules::reset() {
    scoreLeft = scoreRight = 0;
    touchesLeft = touchesRight = 0;
    lastToucher = -1;
    serveSide   = 0;
    gameOver    = false;
    winner      = -1;
}
