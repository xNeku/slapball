#include "raylib.h"
#include "Constants.h"
#include "Character.h"
#include "Ball.h"
#include "ParticleSystem.h"
#include "GameRules.h"
#include "AI.h"
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <algorithm>

enum class GState { MENU, PLAYING, POINT_SCORED, GAME_OVER };

struct Game {
    Character  p1, p2;
    Ball       ball;
    ParticleSystem fx;
    GameRules  rules;
    AI         ai;

    GState     state       = GState::MENU;
    bool       vsAI        = true;
    float      gameTime    = 0.0f;
    float      stateTimer  = 0.0f;
    int        lastPoint   = -1;
    bool       ballOnLeft  = true;

    float      slowTimer   = 0.0f;
    Color      flashColor  = {0,0,0,0};
    float      flashTimer  = 0.0f;

    void init() {
        p1.init(SCREEN_W * 0.25f, GROUND_Y - BODY_R, -1,
                {80, 130, 255, 255}, {60, 100, 210, 255});
        p2.init(SCREEN_W * 0.75f, GROUND_Y - BODY_R,  1,
                {255, 80, 80, 255},  {210, 60, 60, 255});
        ball.serve(rules.serveSide == 0 ? SCREEN_W * 0.25f : SCREEN_W * 0.75f,
                   rules.serveSide == 0);
        ballOnLeft = (ball.x < NET_X);
    }

    void reset() {
        rules.reset();
        init();
        state = GState::PLAYING;
        slowTimer = flashTimer = 0;
    }

    void flash(Color c) { flashColor = c; flashTimer = 0.18f; }
};

static void DrawBackground(float t) {
    ClearBackground({10, 12, 22, 255});

    DrawRectangleGradientV(0, (int)GROUND_Y, SCREEN_W, SCREEN_H - (int)GROUND_Y,
                           {30, 80, 30, 255}, {15, 50, 15, 255});

    float hue = fmodf(t * 8.0f, 360.0f);
    Color gc  = ColorFromHSV(hue, 0.4f, 0.08f);
    for (int x = 0; x < SCREEN_W; x += 60)
        DrawLine(x, 0, x, (int)GROUND_Y, gc);
    for (int y = 0; y < (int)GROUND_Y; y += 60)
        DrawLine(0, y, SCREEN_W, y, gc);

    DrawRectangle(0, (int)GROUND_Y, SCREEN_W, 4, {60, 180, 60, 255});
    DrawRectangle((int)(NET_X - 1), (int)(GROUND_Y - 10), 2, 14, {100, 200, 100, 100});
}

static void DrawNet(float t) {
    float netH = GROUND_Y - NET_TOP_Y;
    DrawRectangle((int)(NET_X - NET_W/2 + 3), (int)NET_TOP_Y + 3, (int)NET_W, (int)netH,
                  {0,0,0,60});
    DrawRectangle((int)(NET_X - NET_W/2), (int)NET_TOP_Y, (int)NET_W, (int)netH,
                  {200, 220, 255, 200});
    for (int y = (int)NET_TOP_Y; y < (int)GROUND_Y; y += 20)
        DrawLine((int)(NET_X - NET_W/2), y, (int)(NET_X + NET_W/2), y, {150,180,255,80});

    float pulse = sinf(t * 3.0f) * 0.3f + 0.7f;
    uint8_t alpha = (uint8_t)(200 * pulse);
    DrawRectangle((int)(NET_X - NET_W/2 - 2), (int)NET_TOP_Y - 4, (int)NET_W + 4, 8,
                  {255, 255, 200, alpha});
}

static void DrawHUD(const Game& g) {
    int sz = 52;
    char buf[16];
    sprintf(buf, "%d", g.rules.scoreLeft);
    int tw = MeasureText(buf, sz);
    DrawText(buf, SCREEN_W/2 - 80 - tw, 18, sz, g.p1.bodyColor);

    DrawText(":", SCREEN_W/2 - 12, 18, sz, LIGHTGRAY);

    sprintf(buf, "%d", g.rules.scoreRight);
    DrawText(buf, SCREEN_W/2 + 24, 18, sz, g.p2.bodyColor);

    auto drawTouches = [](int count, float x, float y, Color c) {
        for (int i = 0; i < MAX_TOUCHES; ++i) {
            Color ic = (i < count) ? c : Color{60, 60, 60, 180};
            DrawCircle((int)(x + i * 18), (int)y, 6, ic);
        }
    };
    drawTouches(g.rules.touchesLeft,  SCREEN_W/2 - 90, 80, g.p1.bodyColor);
    drawTouches(g.rules.touchesRight, SCREEN_W/2 + 36, 80, g.p2.bodyColor);

    const char* serveText = (g.rules.serveSide == 0) ? "< SERVE" : "SERVE >";
    int stw = MeasureText(serveText, 14);
    DrawText(serveText, SCREEN_W/2 - stw/2, 95, 14, GOLD);

    DrawText("P1: A/D move  W jump  |  R reset ball  TAB toggle mode",
             10, SCREEN_H - 20, 12, {100,100,120,200});
    if (!g.vsAI)
        DrawText("P2: Arrow keys move  Up jump",
                 10, SCREEN_H - 36, 12, {100,100,120,200});
    else
        DrawText("AI active — TAB for 2P",
                 10, SCREEN_H - 36, 12, {100,100,120,160});
}

static bool checkLimbHit(const Ball& ball, Character& ch, int playerIdx,
                          GameRules& rules, ParticleSystem& fx) {
    if (!ch.canHit()) return false;

    auto tryHit = [&](Vector2 limbPos, float limbR, float hitPower, bool isArm) -> bool {
        float dx = ball.x - limbPos.x;
        float dy = ball.y - limbPos.y;
        float dist = sqrtf(dx*dx + dy*dy);
        if (dist > BALL_RADIUS + limbR) return false;

        ch.registerHit();

        float dt = 1.0f / TARGET_FPS;
        float nx = (dist > 0.5f) ? dx / dist : 0.0f;
        float ny = (dist > 0.5f) ? dy / dist : -1.0f;

        float vx = nx * hitPower;
        float vy = ny * hitPower - 320.0f;  // always push upward
        if (playerIdx == 0 && vx < 50)  vx = 50  + fabsf(vx) * 0.5f;
        if (playerIdx == 1 && vx > -50) vx = -50 - fabsf(vx) * 0.5f;

        float spd = sqrtf(vx*vx + vy*vy);
        float maxSpd = 1050.0f;
        if (spd > maxSpd) { vx = vx/spd*maxSpd; vy = vy/spd*maxSpd; }

        const_cast<Ball&>(ball).setVelocity(vx, vy, dt);

        Color sparkC = isArm ? Color{255,200,50,255} : Color{255,100,50,255};
        fx.emit(ball.x, ball.y, 18, sparkC, 420.0f);
        fx.screenShake(4.0f);

        return true;
    };

    bool hit = false;
    hit |= tryHit(ch.handPos(0), ch.handRadius(), 620.0f, true);
    hit |= tryHit(ch.handPos(1), ch.handRadius(), 620.0f, true);
    hit |= tryHit(ch.footPos(0), ch.footRadius(), 580.0f, false);
    hit |= tryHit(ch.footPos(1), ch.footRadius(), 580.0f, false);
    hit |= tryHit({ch.bodyX, ch.bodyY}, BODY_R, 500.0f, false);
    Vector2 headP = {ch.pts[P_HEAD].x, ch.pts[P_HEAD].y};
    hit |= tryHit(headP, HEAD_R, 540.0f, true);
    return hit;
}

static void DrawMenu(float t) {
    ClearBackground({8, 8, 20, 255});
    float hue = fmodf(t * 30.0f, 360.0f);

    const char* title = "SLAPBALL";
    int tsz = 88;
    int tw  = MeasureText(title, tsz);
    for (int i = 4; i >= 0; i--) {
        Color c = ColorFromHSV(fmodf(hue + i*15, 360.0f), 0.9f, 0.9f);
        DrawText(title, SCREEN_W/2 - tw/2 + i, 120 + i, tsz, c);
    }
    DrawText(title, SCREEN_W/2 - tw/2, 120, tsz, WHITE);

    float bounce = sinf(t * 3.0f) * 8.0f;
    DrawText("1 - vs AI",       SCREEN_W/2 - 80, (int)(280 + bounce), 30, YELLOW);
    DrawText("2 - 2 Players",   SCREEN_W/2 - 120, 330, 30, LIGHTGRAY);
    DrawText("ESC - Quit",      SCREEN_W/2 - 70,  380, 22, {120,120,140,255});

    DrawText("A/D move  W jump",
             SCREEN_W/2 - 220, SCREEN_H - 40, 16, {100,100,140,200});
}

int main() {
    InitWindow(SCREEN_W, SCREEN_H, "SlapBall");
    SetTargetFPS(TARGET_FPS);
    SetRandomSeed((unsigned)GetTime());

    Game g;
    g.rules.reset();
    g.init();

    while (!WindowShouldClose()) {
        float rawDt = GetFrameTime();
        float dt    = rawDt;
        if (g.slowTimer > 0) { g.slowTimer -= rawDt; dt *= 0.28f; }

        g.gameTime += rawDt;

        if (g.state == GState::MENU) {
            if (IsKeyPressed(KEY_ONE)) { g.vsAI = true;  g.reset(); }
            if (IsKeyPressed(KEY_TWO)) { g.vsAI = false; g.reset(); }
        }

        else if (g.state == GState::PLAYING) {
            bool p1left  = IsKeyDown(KEY_A);
            bool p1right = IsKeyDown(KEY_D);
            if (p1left && !p1right)       g.p1.moveLeft();
            else if (p1right && !p1left)  g.p1.moveRight();
            else                           g.p1.stopMove();
            if (IsKeyPressed(KEY_W))       g.p1.jump();

            if (!g.vsAI) {
                bool p2left  = IsKeyDown(KEY_LEFT);
                bool p2right = IsKeyDown(KEY_RIGHT);
                if (p2left && !p2right)      g.p2.moveLeft();
                else if (p2right && !p2left) g.p2.moveRight();
                else                          g.p2.stopMove();
                if (IsKeyPressed(KEY_UP))     g.p2.jump();
            } else {
                g.ai.update(g.p2, g.ball, dt);
            }

            if (IsKeyPressed(KEY_R))   g.ball.serve(NET_X - 80.0f, false);
            if (IsKeyPressed(KEY_TAB)) g.vsAI = !g.vsAI;

            g.p1.update(dt);
            g.p2.update(dt);
            g.ball.update(dt);
            g.fx.update(dt);

            bool nowOnLeft = (g.ball.x < NET_X);
            if (nowOnLeft != g.ballOnLeft) {
                g.rules.ballCrossedNet(!nowOnLeft);
                g.ballOnLeft = nowOnLeft;
            }

            checkLimbHit(g.ball, g.p1, 0, g.rules, g.fx);
            checkLimbHit(g.ball, g.p2, 1, g.rules, g.fx);

            // Scoring disabled for testing — remove `false &&` to enable
            if (false && g.ball.y + BALL_RADIUS >= GROUND_Y - 2 &&
                fabsf(g.ball.velY(dt > 0 ? dt : 0.016f)) < 80) {
                bool onLeft = (g.ball.x < NET_X);
                g.lastPoint = (onLeft) ? 1 : 0;

                g.rules.ballLanded(onLeft);
                g.state      = GState::POINT_SCORED;
                g.stateTimer = 2.2f;
                g.slowTimer  = 0.6f;

                Color pc = (g.lastPoint == 0) ? g.p1.bodyColor : g.p2.bodyColor;
                g.fx.emitBurst(g.ball.x, g.ball.y, 60, pc);
                g.fx.screenShake(10.0f);
                g.flash(pc);

                if (g.rules.isGameOver()) g.state = GState::GAME_OVER;
            }
        }

        else if (g.state == GState::POINT_SCORED) {
            g.stateTimer -= rawDt;
            g.fx.update(rawDt);
            if (g.stateTimer <= 0) {
                g.p1.init(SCREEN_W * 0.25f, GROUND_Y - BODY_R, -1, g.p1.bodyColor, g.p1.limbColor);
                g.p2.init(SCREEN_W * 0.75f, GROUND_Y - BODY_R,  1, g.p2.bodyColor, g.p2.limbColor);
                g.ball.serve(g.rules.serveSide == 0 ? SCREEN_W * 0.25f : SCREEN_W * 0.75f,
                             g.rules.serveSide == 0);
                g.ballOnLeft = (g.ball.x < NET_X);
                g.state      = GState::PLAYING;
                g.slowTimer  = 0;
            }
        }

        else if (g.state == GState::GAME_OVER) {
            g.fx.update(rawDt);
            if (IsKeyPressed(KEY_R))      g.reset();
            if (IsKeyPressed(KEY_ESCAPE)) g.state = GState::MENU;
        }

        if (g.flashTimer > 0) g.flashTimer -= rawDt;

        BeginDrawing();

        Vector2 off = g.fx.shakeOffset();
        BeginMode2D(Camera2D{{off.x, off.y}, {0,0}, 0, 1});

        if (g.state == GState::MENU) {
            DrawMenu(g.gameTime);
        } else {
            DrawBackground(g.gameTime);
            g.fx.draw();
            DrawNet(g.gameTime);
            g.p1.draw();
            g.p2.draw();
            g.ball.draw(g.gameTime);

            DrawHUD(g);

            if (g.flashTimer > 0) {
                float a = (g.flashTimer / 0.18f) * 120;
                Color fc = {g.flashColor.r, g.flashColor.g, g.flashColor.b, (uint8_t)a};
                DrawRectangle(0, 0, SCREEN_W, SCREEN_H, fc);
            }

            if (g.state == GState::POINT_SCORED) {
                const char* msg = (g.lastPoint == 0) ? "POINT P1!" : "POINT P2!";
                Color mc = (g.lastPoint == 0) ? g.p1.bodyColor : g.p2.bodyColor;
                int msz = 58;
                int mtw = MeasureText(msg, msz);
                float bounce = sinf(g.gameTime * 8.0f) * 6.0f;
                DrawText(msg, SCREEN_W/2 - mtw/2 + 3, (int)(SCREEN_H/2 - 30 + bounce + 3), msz, {0,0,0,120});
                DrawText(msg, SCREEN_W/2 - mtw/2,     (int)(SCREEN_H/2 - 30 + bounce),     msz, mc);
            }

            if (g.state == GState::GAME_OVER) {
                DrawRectangle(0, 0, SCREEN_W, SCREEN_H, {0,0,0,160});
                const char* win = (g.rules.winner == 0) ? "P1 WINS!" : "P2 WINS!";
                Color wc = (g.rules.winner == 0) ? g.p1.bodyColor : g.p2.bodyColor;
                int wsz = 72;
                int wtw = MeasureText(win, wsz);
                DrawText(win, SCREEN_W/2 - wtw/2, SCREEN_H/2 - 80, wsz, wc);

                char score[32];
                sprintf(score, "%d - %d", g.rules.scoreLeft, g.rules.scoreRight);
                int stw = MeasureText(score, 40);
                DrawText(score, SCREEN_W/2 - stw/2, SCREEN_H/2 + 10, 40, WHITE);

                DrawText("R - Rematch   ESC - Menu",
                         SCREEN_W/2 - 150, SCREEN_H/2 + 70, 22, LIGHTGRAY);
            }
        }

        EndMode2D();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
