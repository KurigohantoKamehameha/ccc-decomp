#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/camera_globals.h"
#include "game/vec_copy.h"

namespace {

typedef struct Camera
{
    char pad00[0x48];
    unsigned int flags;
    char pad4C[0x2E4];
    Pos3W position;
    Pos3W focus;
    char pad350[0x160];
    Pos3W nextFocus;
    Pos3W nextPosition;
} Camera;

} // namespace

extern "C" {
extern void GameCamera_GetUnitPoint(Camera *, int, int, Pos3W *, float, float, float);
extern void GameCamera_PlaceAround(
    Camera *, Pos3W *, Pos3W *, const Pos3W *, float, float, float, float);

void Battle_PlaceNextCamera(Battle *setup)
{
    Camera *camera = ((Camera *)g_Camera);
    Pos3W focus = camera->focus;
    Pos3W position = camera->position;
    Pos3W relative;
    Pos3W pivot;

    Battle_GetAxis(setup, (Pos3W *)&pivot, (Pos3W *)&relative);
    GameCamera_GetUnitPoint(
        ((Camera *)g_Camera), setup->cameraUnit, setup->cameraPoint, &position, setup->cameraX, setup->cameraY, setup->cameraZ);
    GameCamera_PlaceAround(((Camera *)g_Camera), &focus, &position, &pivot, setup->cameraDist, setup->cameraPitch, setup->cameraYaw,
        setup->cameraRoll);

    ((Camera *)g_Camera)->nextFocus = focus;
    ((Camera *)g_Camera)->flags |= 0x20;
    ((Camera *)g_Camera)->nextPosition = position;
    ((Camera *)g_Camera)->flags |= 0x20;
}
}
