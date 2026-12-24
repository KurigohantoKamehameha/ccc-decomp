#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

extern "C" {
void GameCamera_SetShotBlend(GameCamera *camera, int i, float blendRates, int blendShots)
{
    if (i < 0 || (unsigned int)i >= 8)
        return;
    if (blendRates < 0.0f)
        blendRates = 0.0f;
    else if (!(blendRates <= 1.0f))
        blendRates = 1.0f;
    camera->blendShots[i] = blendShots;
    camera->blendRates[i] = blendRates;
}
}
