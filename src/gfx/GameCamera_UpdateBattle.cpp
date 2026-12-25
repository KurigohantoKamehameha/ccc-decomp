#include "game/vec_ops.h"
#include "game/game_camera_funcs.h"

using namespace vec_ops;

struct GameCameraView {
    char p00[0x70];
    Pos3W viewEye, viewTarget;
    char p90[0x2A0];
    Pos3W target, eye;
    char p350[0x8C];
    int mode;
    char p3E0[4];
    float aroundAngle;
    char p3E8[8];
    int viewKind;

    void PutEye(Pos3W *r) const
    {
        r->x = eye.x;
        r->y = eye.y;
        r->z = eye.z;
    }

    int Mode() const { return mode; }

    void PutAt(Pos3W *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }
};

extern "C" {
void GameCamera_UpdateBattle(GameCameraView *cam)
{
    Pos3W t, eye, at, n;
    Pos3W *pt = &t, *pn = &n;
    Copy(t, cam->eye);
    eye = t;
    cam->PutAt(&t);
    at = t;
    int active = 1;
    switch (cam->mode) {
    case 0:
        cam->aroundAngle = 90.0f;
        GameCamera_GetBattleView((GameCamera *)cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        GameCamera_SetBattleMode((GameCamera *)cam, 3);
        break;
    case 1:
        active = 0;
        break;
    case 2:
        GameCamera_GetBattleView((GameCamera *)cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        GameCamera_SetBattleMode((GameCamera *)cam, 3);
        break;
    case 3:
        GameCamera_GetBattleView((GameCamera *)cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        Add(n, cam->viewEye, (eye - cam->viewEye) * 0.25f);
        eye = n;
        Add(n, cam->viewTarget, (at - cam->viewTarget) * 0.25f);
        at = n;
        break;
    case 4:
        GameCamera_GetBattleView((GameCamera *)cam, (Vec3WA *)&eye, (Vec3WA *)&at, cam->viewKind);
        break;
    }
    if (active) {
        cam->eye = eye;
        cam->target = at;
    }
}
}
