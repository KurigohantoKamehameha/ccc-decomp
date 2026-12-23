#include "game/camera.h"

extern "C" Camera* g_Camera;
extern "C" float EffectCamera_GetNear(void){ if (!(g_Camera == 0)) { return g_Camera->projection[2]; } return 0.0f; }
