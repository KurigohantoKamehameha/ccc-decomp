#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"
#include "game/game_camera_funcs.h"

using namespace vec_ops;

extern "C" {
int Battle_GetDistanceBand(Battle *, float);
}

extern "C" Battle *Battle_Get(void);
extern "C" void Battle_GetAxis(Battle *battle, Pos3W *dir, Pos3W *mid);

void GameCamera_GetBattleView(GameCamera *camera, Vec3WA *at, Vec3WA *eye, int mode)
{
    at->x = at->y = at->z = 0;
    eye->x = eye->y = eye->z = 0;
    Battle *battle = Battle_Get();
    Vec3WA dir;
    if (battle) {
        Battle_GetAxis(battle, (Pos3W *)&dir, (Pos3W *)eye);
        float len = Length(dir);
        float dist = 0, angle = 0, minDist = 0, maxDist = 0, angle0 = 0, angle1 = 0, angle2 = 0, y = 0, tilt = 0;
        float roll;
        BattleCameraData *st = battle->camera;
        BattleCameraData *data = st;
        BattleCameraView *evenView = &st->evenView, *finishView = &st->finishView;
        roll = 0;
        switch (mode) {
        case 0:
            minDist = data->minDist;
            maxDist = data->maxDist;
            angle0 = data->angles[0];
            angle1 = data->angles[1];
            angle2 = data->angles[2];
            y = data->y;
            tilt = data->tilt;
            roll = data->roll;
            camera->aroundAngle = 90.0f;
            break;
        case 1:
            minDist = evenView->minDist;
            maxDist = evenView->maxDist;
            angle0 = evenView->angles[0];
            angle1 = evenView->angles[1];
            angle2 = evenView->angles[2];
            y = evenView->y;
            tilt = evenView->tilt;
            roll = evenView->roll;
            camera->aroundAngle = 90.0f;
            break;
        case 2:
            minDist = finishView->minDist;
            maxDist = finishView->maxDist;
            angle0 = finishView->angles[0];
            angle1 = finishView->angles[1];
            angle2 = finishView->angles[2];
            y = finishView->y;
            tilt = finishView->tilt;
            roll = finishView->roll;
            camera->aroundAngle = 90.0f;
            break;
        }
        switch (Battle_GetDistanceBand(battle, len)) {
        case 0:
            dist = minDist;
            angle = angle0;
            break;
        case 1:
            dist = 0.25f * (len - 2.0f) * (maxDist - minDist) + minDist;
            angle = angle1;
            break;
        case 2:
            dist = maxDist;
            angle = angle2;
            break;
        }
        eye->y = y;
        GameCamera_PlaceAround((Camera *)camera, at, eye, &dir, dist, angle, camera->aroundAngle, tilt);
        GameCamera_SetFov(camera, 0.017453292f * tilt);
        GameCamera_SetRoll(camera, roll);
    }
}
