#include "game/battle.h"

namespace {

struct __attribute__((aligned(16))) CameraVector {
    float x;
    float y;
    float z;

    CameraVector() {}

    CameraVector(const CameraVector &other) : x(other.x), y(other.y), z(other.z) {}
};

typedef struct Camera
{
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    CameraVector position;
    CameraVector focus;
    char pad350[0x160];
    CameraVector nextFocus;
    CameraVector nextPosition;
} Camera;

} // namespace

extern "C" {

extern Camera *g_Camera;
extern void Battle_GetAxis(Battle *, CameraVector *, CameraVector *);
extern void GameCamera_GetUnitPoint(Camera *, int, int, CameraVector *, float, float, float);
extern void GameCamera_PlaceAround(
    Camera *, CameraVector *, CameraVector *, const CameraVector *, float, float, float, float);

void Battle_PlaceNextCamera(Battle *setup)
{
    Camera *camera = g_Camera;
    CameraVector focus = camera->focus;
    CameraVector position = camera->position;
    CameraVector relative;
    CameraVector pivot;

    Battle_GetAxis(setup, &pivot, &relative);
    GameCamera_GetUnitPoint(
        g_Camera, setup->cameraUnit, setup->cameraPoint, &position, setup->cameraX, setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround(g_Camera, &focus, &position, &pivot, setup->cameraDist, setup->cameraPitch, setup->cameraYaw,
        setup->cameraRoll);

    g_Camera->nextFocus = focus;
    g_Camera->flags |= 0x20;
    g_Camera->nextPosition = position;
    g_Camera->flags |= 0x20;
}
}
