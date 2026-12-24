#include "game/game_camera.h"

extern "C" void GameCamera_StartOrbit(struct GameCamera *camera, int a, int b, float x, float y, int c, float z)
{
    camera->orbitXFrames = a;
    camera->orbitYFrames = b;
    camera->orbitXStep = x;
    camera->orbitYStep = y;
    camera->dollyFrames = c;
    camera->dollyStep = z;
    camera->flags |= 0x20;
}
