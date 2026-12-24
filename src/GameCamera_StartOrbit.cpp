#include "game/game_camera.h"

extern "C" void GameCamera_StartOrbit(struct GameCamera *camera, int orbitXFrames, int orbitYFrames, float orbitXStep,
    float orbitYStep, int dollyFrames, float dollyStep)
{
    camera->orbitXFrames = orbitXFrames;
    camera->orbitYFrames = orbitYFrames;
    camera->orbitXStep = orbitXStep;
    camera->orbitYStep = orbitYStep;
    camera->dollyFrames = dollyFrames;
    camera->dollyStep = dollyStep;
    camera->flags |= 0x20;
}
