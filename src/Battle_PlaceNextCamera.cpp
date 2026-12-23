#include "game/battle.h"

namespace {

struct __attribute__((aligned(16))) CameraVector {
    float x;
    float y;
    float z;
    CameraVector() {}

    CameraVector(const CameraVector &other) : x(other.x), y(other.y), z(other.z) {}
};

typedef struct {
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    CameraVector position;
    CameraVector focus;
    char pad350[0x160];
    CameraVector nextFocus;
    CameraVector nextPosition;
} Camera;



}

extern "C" {

extern Camera *g_Camera;
extern void Battle_GetAxis(Battle *, CameraVector *, CameraVector *);
extern void GameCamera_GetUnitPoint(Camera *, int, int, CameraVector *, float, float, float);
extern void GameCamera_PlaceAround(Camera *, CameraVector *, CameraVector *, const CameraVector *, float, float, float, float);

void Battle_PlaceNextCamera(Battle *setup)
{
    Camera *camera = g_Camera;
    CameraVector focus = camera->focus;
    CameraVector position = camera->position;
    CameraVector relative;
    CameraVector pivot;

    Battle_GetAxis(setup, &pivot, &relative);
    GameCamera_GetUnitPoint(g_Camera, setup->f388, setup->f38C, &position,
                  setup->f390, setup->f394, setup->f398);
    GameCamera_PlaceAround(g_Camera, &focus, &position, &pivot,
                  setup->f39C, setup->f3A0, setup->f3A4, setup->f3A8);

    g_Camera->nextFocus = focus;
    g_Camera->flags |= 0x20;
    g_Camera->nextPosition = position;
    g_Camera->flags |= 0x20;
}

}
