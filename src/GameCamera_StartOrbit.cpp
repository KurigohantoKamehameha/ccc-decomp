#include "game/game_camera.h"

extern "C" void GameCamera_StartOrbit(struct GameCamera *s, int a, int b, float x, float y, int c, float z){ s->f528 = a; s->f52C = b; s->f530 = x; s->f534 = y; s->f538 = c; s->f53C = z; s->flags |= 0x20; }
