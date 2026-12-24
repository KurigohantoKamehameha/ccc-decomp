#include "game/game_camera.h"
#include "game/game_camera_funcs.h"

void GameCamera_StartOrbit(GameCamera *camera, int orbitXFrames, int orbitYFrames, float orbitXStep, float orbitYStep, int dollyFrames, float dollyStep)
{
    camera->orbitXFrames = orbitXFrames;
    camera->orbitYFrames = orbitYFrames;
    camera->orbitXStep = orbitXStep;
    camera->orbitYStep = orbitYStep;
    camera->dollyFrames = dollyFrames;
    camera->dollyStep = dollyStep;
    camera->flags |= 0x20;
}
