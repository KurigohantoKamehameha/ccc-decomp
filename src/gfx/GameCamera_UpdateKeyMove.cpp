#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/vec_ops.h"
#include "game/battle_camera_funcs.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/game_camera_funcs.h"

using namespace vec_ops;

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

inline float Max(const float &a, const float &b)
{
    return a < b ? b : a;
}

inline BattleUnit *At(BattleUnit **u, int i)
{
    if (i < 0 || i >= 4)
        return 0;
    return u[i];
}

inline void ClampMin(Pos3W *p)
{
    p->y = Max(p->y, 0.0f);
}

void GameCamera_UpdateKeyMove(CamN *camera)
{
    BattleView *battle = (BattleView *)Battle_Get();
    if (!battle)
        return;
    Pos3W t, eye, at;
    Pos3W *pt = &t;
    Copy(t, camera->eye);
    eye = t;
    CamN *c2 = camera;
    t.x = c2->target.x;
    t.y = c2->target.y;
    t.z = c2->target.z;
    at = t;
    if (camera->shotFrame == 0) {
        GameCamera_SetRoll((GameCamera *)camera, 0.0f);
        GameCamera_StartRollStep((GameCamera *)camera, 0, 0.0f);
        BattleUnit **units = battle->units;
        int row = BattleCamera_GetMoveRow(units[0], units[1]);
        BattleCameraMove move = battle->Tab()->moves[row][camera->lastRandomShot];
        BattleCameraKey k0 = move.from, k1 = move.to;
        if (!At(units, k0.unit))
            return;
        Pos3W ea, eb, ta, tb, dir;
        int un;
        BattleCameraKey e;
        int *pun = &un;
        for (int i = 0; i < 2; i++) {
            BattleCameraKey *key = i == 0 ? &k0 : &k1;
            e = *key;
            BattleUnit *unit = At(units, e.unit);
            if (!unit)
                return;
            Pos3W *pa, *pe;
            if (i == 0) {
                pa = &ea;
                pe = &eb;
            } else {
                pa = &ta;
                pe = &tb;
            }
            BattleUnit_GetForward(unit, (Vec3 *)&dir);
            camera->shotForward = dir;
            GameCamera_GetUnitPoint((GameCamera *)camera, e.unit, e.part, (Vec3A *)pe, 0.0f, 0.0f, 0.0f);
            ClampMin(pe);
            GameCamera_PlaceAround((Camera *)camera, (Vec3WA *)pa, (const Vec3WA *)pe,
                (const Vec3WA *)&camera->shotForward, e.dist, e.pitch, e.yaw, e.roll);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f)
                GameCamera_GetUnitPoint(
                    (GameCamera *)camera, e.unit, e.part, (Vec3A *)pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea;
        at = eb;
        if (move.frames > 0) {
            int mode = move.mode == 0 ? 0 : move.mode == 1 ? 1 : 2;
            GameCamera_SetMode((GameCamera *)camera, 4, 0);
            camera->S4(mode);
            camera->S3(move.frames);
            camera->Pa(eye);
            camera->Pb(at);
            camera->Pc(ta);
            camera->Pd(tb);
            GameCamera_ClearMove((GameCamera *)camera);
        }
        GameCamera_SetRoll((GameCamera *)camera, k0.cameraRoll);
    }
    camera->eye = eye;
    camera->target = at;
    camera->shotFrame++;
}
