# SlapBall

**2D ragdoll volleyball — physics-driven gameplay built with C++17 and raylib.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-blue?style=flat-square)
![raylib](https://img.shields.io/badge/raylib-5.x-orange?style=flat-square)
![License: MIT](https://img.shields.io/badge/License-MIT-green?style=flat-square)
![Platform](https://img.shields.io/badge/Platform-macOS%20%2F%20Linux-lightgrey?style=flat-square)

> 📸 Screenshot coming soon

## About

Two ragdoll players on opposite sides of a net. Hit the ball with any body part — head, torso, arms, legs. There are no dedicated attack buttons: movement and jumps create all the plays. Get the physics working for you and the ball goes exactly where you want it.

## How it plays

- Jump into the ball to hit it — timing and momentum are everything
- Every body part is a valid hit surface
- Aerial movement creates spin opportunities (coming soon)
- First to 11 points wins
- Play vs AI or local 2-player split keyboard

## Technical highlights

- **Verlet integration** — all ragdoll limbs simulated with position-based Verlet physics. Velocity is implicit: `vel = pos - prev_pos`. Natural energy conservation with no explicit spring constants to tune.
- **Constraint satisfaction** — distance constraints solved with iterative Jakobsen relaxation (6 iterations/frame). Stiffness tunable per constraint.
- **Decoupled body + limbs** — character body uses semi-implicit Euler for direct control responsiveness. Limbs are free Verlet points anchored to pinned skeleton nodes, giving the ragdoll feel without losing movement precision.
- **Simple AI** — state machine with reaction delay timer and ball trajectory prediction. Difficulty tunable via a single `0–1` float.

## Build

**Dependencies:** C++17 compiler, CMake ≥ 3.15, raylib

```sh
git clone <repo>
cd slapball
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make
./SlapBall
```

## Controls

|         | Player 1  | Player 2 |
|---------|-----------|----------|
| Move    | `A` / `D` | `←` / `→` |
| Jump    | `W`       | `↑`       |

Extra keys: `R` reset ball &nbsp;|&nbsp; `TAB` toggle AI/2P &nbsp;|&nbsp; `ESC` menu

## Project structure

| File | Description |
|------|-------------|
| `main.cpp` | Game loop, input, rendering, hit detection |
| `Character.h/cpp` | Ragdoll player — body physics + skeleton |
| `VerletBody.h` | Verlet point and distance constraint primitives |
| `Ball.h/cpp` | Ball physics with spin and net collision |
| `AI.h/cpp` | Simple state-machine opponent |
| `GameRules.h/cpp` | Scoring, touch tracking, serve logic |
| `ParticleSystem.h/cpp` | Spark effects and screen shake |
| `Constants.h` | Tunable physics and gameplay values |

## License

MIT — see [LICENSE](LICENSE).
