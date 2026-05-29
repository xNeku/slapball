#pragma once
#include "Constants.h"

enum class PointSide { LEFT, RIGHT };

struct GameRules {
    int  scoreLeft  = 0;
    int  scoreRight = 0;

    int  touchesLeft  = 0;
    int  touchesRight = 0;
    int  lastToucher  = -1;  // 0 = p1 left, 1 = p2 right, -1 = none
    int  serveSide    = 0;   // 0 = left serves, 1 = right serves

    bool gameOver = false;
    int  winner   = -1;

    // Returns false on fault (double touch or touch limit exceeded)
    bool registerTouch(int playerIdx);

    PointSide ballLanded(bool onLeftSide);
    void      ballCrossedNet(bool toRightSide);
    void      awardPoint(PointSide winner);
    bool      isGameOver() const { return gameOver; }

    void reset();
};
