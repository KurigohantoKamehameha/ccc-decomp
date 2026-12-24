#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/game_camera.h"
#include "game/vec_ops.h"

extern "C" {
void Battle_GetAxis(Battle *, Vec3WA *, Vec3WA *);

int Battle_GetDistanceBand(Battle *, float);
void GameCamera_PlaceAround(GameCamera *, Vec3WA *, Vec3WA *, Vec3WA *, float, float, float, float);
void GameCamera_SetFov(GameCamera *, float);
void GameCamera_SetRoll(GameCamera *, float);
}

extern "C" void GameCamera_GetBattleView(GameCamera *camera, Vec3WA *at, Vec3WA *eye, int mode)
{
    at->x = at->y = at->z = 0;
    eye->x = eye->y = eye->z = 0;
    Battle *b = Battle_Get();
    Vec3WA dir;
    if (b) {
        Battle_GetAxis(b, &dir, eye);
        float len = Length(dir);
        float dist = 0, angle = 0, lo = 0, hi = 0, da = 0, db = 0, dc = 0, y = 0, tilt = 0;
        float roll;
        BattleCameraData *st = b->camera;
        BattleCameraData *a = st;
        BattleCameraView *b1 = &st->evenView, *b2 = &st->finishView;
        roll = 0;
        switch (mode) {
        case 0:
            lo = a->minDist;
            hi = a->maxDist;
            da = a->angles[0];
            db = a->angles[1];
            dc = a->angles[2];
            y = a->y;
            tilt = a->tilt;
            roll = a->roll;
            camera->aroundAngle = 90.0f;
            break;
        case 1:
            lo = b1->minDist;
            hi = b1->maxDist;
            da = b1->angles[0];
            db = b1->angles[1];
            dc = b1->angles[2];
            y = b1->y;
            tilt = b1->tilt;
            roll = b1->roll;
            camera->aroundAngle = 90.0f;
            break;
        case 2:
            lo = b2->minDist;
            hi = b2->maxDist;
            da = b2->angles[0];
            db = b2->angles[1];
            dc = b2->angles[2];
            y = b2->y;
            tilt = b2->tilt;
            roll = b2->roll;
            camera->aroundAngle = 90.0f;
            break;
        }
        switch (Battle_GetDistanceBand(b, len)) {
        case 0:
            dist = lo;
            angle = da;
            break;
        case 1:
            dist = 0.25f * (len - 2.0f) * (hi - lo) + lo;
            angle = db;
            break;
        case 2:
            dist = hi;
            angle = dc;
            break;
        }
        eye->y = y;
        GameCamera_PlaceAround(camera, at, eye, &dir, dist, angle, camera->aroundAngle, tilt);
        GameCamera_SetFov(camera, 0.017453292f * tilt);
        GameCamera_SetRoll(camera, roll);
    }
}
