#include "game/camera.h"

struct S2;
struct S2 { float f0; };

extern "C" Camera* g_Camera;
extern "C" float EffectCamera_LoadNear(S2* p0){ if (!(g_Camera == 0)) { p0->f0 = g_Camera->projection[2]; } return p0->f0; }
