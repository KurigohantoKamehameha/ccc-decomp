#include "game/battle.h"

extern "C" int g_Camera;
extern "C" int GameCamera_SetNear(int, float);
extern "C" int GameCamera_SetFar(int, float);
extern "C" int Battle_RestoreClip(Battle* p0){ GameCamera_SetNear(g_Camera, p0->f44C); int r1 = GameCamera_SetFar(g_Camera, p0->f450); return r1; }
