#include "game/game_camera.h"

void GameCamera_SetShotBlend(struct GameCamera *camera, int i, float v, int x)
{
    if (i < 0 || (unsigned int)i >= 8) return;
    if (v < 0.0f) v = 0.0f;
    else if (!(v <= 1.0f)) v = 1.0f;
    camera->blendShots[i] = x;
    camera->blendRates[i] = v;
}
