#include "game/save.h"
#include "game/vec_ops.h"
#include "game/game_camera_funcs.h"
#include "game/camera_globals.h"

using namespace vec_ops;

struct Cam {
    char p00[0x48];
    int flags;
    char p4C[4];
    char camera[0x14];
    float fov;
    char p68[8];
    Pos3W viewEye, viewTarget;
    char p90[0x10];
    float roll;
    char pA4[0x27C];
    int kind;
    char p324[0xC];
    Pos3W target, eye;
    char p350[0x88];
    int modeFrames;
    char p3DC[0x104];
    Pos3W shakeEye, shakeTarget;
    char p500[0x58];
    float camAnimTime;
    void *camAnim;
    unsigned char camAnimPaused, camAnimLoop;
    char p562[0xE];
    char moveTarget[0x10];
    float moveYaw, moveScale;

    Pos3W At() const { return target; }

    Pos3W Eye() const { return eye; }

    void PutAt(Pos3W *r) const
    {
        r->x = target.x;
        r->y = target.y;
        r->z = target.z;
    }

    void PutEye(Pos3W *r) const
    {
        r->x = eye.x;
        r->y = eye.y;
        r->z = eye.z;
    }

    void SetEye(Pos3W &t, const Pos3W *v)
    {
        if (v)
            t = *v;
        eye = t;
    }

    void SetAt(Pos3W &t, const Pos3W *v)
    {
        if (v)
            t = *v;
        target = t;
    }
};

extern "C" {
void CamAnim_Apply(void *, char *, float *, char *, float, unsigned char);

void GameCamera_Update(Cam *cam)
{
    int upd = 0;
    Pos3W t, u;
    Pos3W *pt = &t, *pu = &u;
    switch (cam->kind) {
    case 1:
    case 15:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFollow((GameCamera *)cam);
        break;
    case 2:
        GameCamera_UpdateBattle((GameCameraView *)cam);
        upd = 1;
        break;
    case 3:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateFixed((GameCamera *)cam);
        break;
    case 4:
        if (g_GameState.pauseMode)
            break;
        GameCamera_UpdateMove((GameCamera *)cam);
        upd = 1;
    case 5:
        break;
    case 6:
    case 9:
        GameCamera_UpdateOnPath((GameCamera *)cam);
        break;
    case 7:
        GameCamera_UpdateShot((GameCamera *)cam);
        upd = 1;
        break;
    case 8:
        if (!g_GameState.pauseMode)
            GameCamera_UpdateOrbit((GameCamera *)cam);
        break;
    case 11:
        GameCamera_UpdateKeyMove((CamN *)cam);
        break;
    case 12: {
        if (cam->camAnim && !cam->camAnimPaused) {
            cam->camAnimTime += cam->moveScale;
            CamAnim_Apply(
                cam->camAnim, cam->camera, &cam->camAnimTime, cam->moveTarget, cam->moveYaw, cam->camAnimLoop);
        }
        ((Cam *)g_Camera)->SetEye(t, &cam->viewEye);
        ((Cam *)g_Camera)->SetAt(t, &cam->viewTarget);
        GameCamera_SetFov((GameCamera *)((Cam *)g_Camera), cam->fov);
        GameCamera_SetRoll((GameCamera *)((Cam *)g_Camera), cam->roll);
        break;
    }
    case 13:
        GameCamera_UpdateFollow((GameCamera *)cam);
        break;
    case 14:
        GameCamera_UpdateBattleKey((GameCameraView *)cam);
        break;
    case 10:
        GameCamera_ApplyViewport((GameCamera *)cam, 0);
        break;
    }
    if (upd) {
        Copy(u, cam->eye);
        cam->shakeEye = u;
        cam->PutAt(&u);
        cam->shakeTarget = u;
    }
    GameCamera_UpdateShake((GameCamera *)cam);
    GameCamera_StepRoll((GameCamera *)cam);
    GameCamera_StepFov((GameCamera *)cam);
    GameCamera_ApplyToCamera((GameCamera *)cam);
    if (++cam->modeFrames >= 4)
        cam->flags &= ~0x100;
}
}
