#include "game/game_camera.h"

extern "C" void GameCamera_StartOrbit(struct GameCamera *s, int a, int b, float x, float y, int c, float z){ s->orbitXFrames = a; s->orbitYFrames = b; s->orbitXStep = x; s->orbitYStep = y; s->dollyFrames = c; s->dollyStep = z; s->flags |= 0x20; }
