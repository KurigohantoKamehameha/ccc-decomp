#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/vec_ops.h"

struct Unit;

struct BattleView : Battle {
    BattleCameraData *Tab() const { return camera; }
};

struct Cam {
    char pad0[0x48];
    int flags;
    char pad4C[0x2E4];
    Pos3W target, eye;
    char pad350[0xB0];
    Pos3W shotForward;
    int shotFrame;
    char pad414[0x30];
    int lastRandomShot;
    char pad448[0x48];
    Pos3W moveFromEye, moveFromTarget, moveToEye, moveToTarget;
    char pad4D0[4];
    int moveFrames, moveEase;
};

struct CamM : Cam {
    void S4(int v)
    {
        moveEase = v;
        flags |= 0x20;
    }

    void S3(int v)
    {
        moveFrames = v;
        flags |= 0x20;
    }

    void Pa(const Pos3W &v)
    {
        moveFromEye = v;
        flags |= 0x20;
    }

    void Pb(const Pos3W &v)
    {
        moveFromTarget = v;
        flags |= 0x20;
    }

    void Pc(const Pos3W &v)
    {
        moveToEye = v;
        flags |= 0x20;
    }

    void Pd(const Pos3W &v)
    {
        moveToTarget = v;
        flags |= 0x20;
    }
};

struct CamN : CamM {};

extern "C" {
void GameCamera_SetRoll(CamM *, float);
void GameCamera_StartRollStep(CamM *, int, float);
int BattleCamera_GetMoveRow(BattleUnit *, BattleUnit *);
void BattleUnit_GetForward(BattleUnit *, Pos3W *);
void GameCamera_GetUnitPoint(CamM *, int, int, Pos3W *, float, float, float);
void GameCamera_PlaceAround(CamM *, Pos3W *, Pos3W *, Pos3W *, float, float, float, float);
void GameCamera_SetMode(CamM *, int, int);
void GameCamera_ClearMove(CamM *);
}

inline float MaxR(const float &a, const float &b)
{
    return a < b ? b : a;
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void ClampLo(Pos3W *p)
{
    p->y = MaxR(p->y, 0.0f);
}

extern "C" void GameCamera_UpdateKeyMove(CamN *cam)
{
    BattleView *b = (BattleView *)Battle_Get();
    if (!b)
        return;
    Pos3W t, eye, at;
    Pos3W *pt = &t;
    Copy(t, cam->eye);
    eye = t;
    CamN *c2 = cam;
    t.x = c2->target.x;
    t.y = c2->target.y;
    t.z = c2->target.z;
    at = t;
    if (cam->shotFrame == 0) {
        GameCamera_SetRoll(cam, 0.0f);
        GameCamera_StartRollStep(cam, 0, 0.0f);
        BattleUnit **us = b->units;
        int r = BattleCamera_GetMoveRow(us[0], us[1]);
        BattleCameraMove sh = b->Tab()->moves[r][cam->lastRandomShot];
        BattleCameraKey k0 = sh.from, k1 = sh.to;
        if (!At(us, k0.unit))
            return;
        Pos3W ea, eb, ta, tb, dir;
        int un;
        BattleCameraKey e;
        int *pun = &un;
        for (int i = 0; i < 2; i++) {
            BattleCameraKey *p = i == 0 ? &k0 : &k1;
            e = *p;
            BattleUnit *u = At(us, e.unit);
            if (!u)
                return;
            Pos3W *pa, *pe;
            if (i == 0) {
                pa = &ea;
                pe = &eb;
            } else {
                pa = &ta;
                pe = &tb;
            }
            BattleUnit_GetForward(u, &dir);
            cam->shotForward = dir;
            GameCamera_GetUnitPoint(cam, e.unit, e.part, pe, 0.0f, 0.0f, 0.0f);
            ClampLo(pe);
            GameCamera_PlaceAround(cam, pa, pe, &cam->shotForward, e.dist, e.pitch, e.yaw, e.roll);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f)
                GameCamera_GetUnitPoint(cam, e.unit, e.part, pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea;
        at = eb;
        if (sh.frames > 0) {
            int m = sh.mode == 0 ? 0 : sh.mode == 1 ? 1 : 2;
            GameCamera_SetMode(cam, 4, 0);
            cam->S4(m);
            cam->S3(sh.frames);
            cam->Pa(eye);
            cam->Pb(at);
            cam->Pc(ta);
            cam->Pd(tb);
            GameCamera_ClearMove(cam);
        }
        GameCamera_SetRoll(cam, k0.cameraRoll);
    }
    cam->eye = eye;
    cam->target = at;
    cam->shotFrame++;
}
