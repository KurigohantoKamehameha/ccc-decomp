#include "game/battle.h"
#include "game/battle_camera.h"

struct __attribute__((aligned(16))) V { float x, y, z; int w; V() {} V(const V &o) : x(o.x), y(o.y), z(o.z) {} };
inline void Copy(V &o, const V &r) { o.x = r.x; o.y = r.y; o.z = r.z; }
struct Unit;

struct BattleView : Battle {
    BattleCameraData *Tab() const { return camera; }
};

struct Cam {
    char pad0[0x48]; int f48; char pad4C[0x2E4]; V target, f340; char pad350[0xB0]; V f400; int f410; char pad414[0x30]; int f444; char pad448[0x48]; V f490, f4A0, f4B0, f4C0; char pad4D0[4]; int f4D4, f4D8;
};
struct CamM : Cam {
    void S4(int v) { f4D8 = v; f48 |= 0x20; }
    void S3(int v) { f4D4 = v; f48 |= 0x20; }
    void Pa(const V &v) { f490 = v; f48 |= 0x20; }
    void Pb(const V &v) { f4A0 = v; f48 |= 0x20; }
    void Pc(const V &v) { f4B0 = v; f48 |= 0x20; }
    void Pd(const V &v) { f4C0 = v; f48 |= 0x20; }
};
struct CamN : CamM { };
extern "C" {
void GameCamera_SetRoll(CamM *, float);
void GameCamera_StartRollStep(CamM *, int, float);
int BattleCamera_GetMoveRow(BattleUnit *, BattleUnit *);
void BattleUnit_GetForward(BattleUnit *, V *);
void GameCamera_GetUnitPoint(CamM *, int, int, V *, float, float, float);
void GameCamera_PlaceAround(CamM *, V *, V *, V *, float, float, float, float);
void GameCamera_SetMode(CamM *, int, int);
void GameCamera_ClearMove(CamM *);
}
inline float MaxR(const float &a, const float &b) { return a < b ? b : a; }
inline BattleUnit *At(BattleUnit **u, int i) { if (i < 0 || i >= 4) return 0; return u[i]; }
inline void ClampLo(V *p) { p->y = MaxR(p->y, 0.0f); }
extern "C" void GameCamera_UpdateKeyMove(CamN *cam)
{
    BattleView *b = (BattleView *)Battle_Get();
    if (!b) return;
    V t, eye, at; V *pt = &t; Copy(t, cam->f340); eye = t; CamN *c2 = cam; t.x = c2->target.x; t.y = c2->target.y; t.z = c2->target.z; at = t;
    if (cam->f410 == 0) {
        GameCamera_SetRoll(cam, 0.0f);
        GameCamera_StartRollStep(cam, 0, 0.0f);
        BattleUnit **us = b->units;
        int r = BattleCamera_GetMoveRow(us[0], us[1]); BattleCameraMove sh = b->Tab()->moves[r][cam->f444];
        BattleCameraKey k0 = sh.from, k1 = sh.to;
        if (!At(us, k0.unit)) return;
        V ea, eb, ta, tb, dir; int un; BattleCameraKey e; int *pun = &un;
        for (int i = 0; i < 2; i++) {
            BattleCameraKey *p = i == 0 ? &k0 : &k1;
            e = *p;
            BattleUnit *u = At(us, e.unit);
            if (!u) return;
            V *pa, *pe;
            if (i == 0) { pa = &ea; pe = &eb; } else { pa = &ta; pe = &tb; }
            BattleUnit_GetForward(u, &dir);
            cam->f400 = dir;
            GameCamera_GetUnitPoint(cam, e.unit, e.part, pe, 0.0f, 0.0f, 0.0f);
            ClampLo(pe);
            GameCamera_PlaceAround(cam, pa, pe, &cam->f400, e.dist, e.pitch, e.yaw, e.roll);
            if (e.offsetX != 0.0f || e.offsetY != 0.0f || e.offsetZ != 0.0f) GameCamera_GetUnitPoint(cam, e.unit, e.part, pe, e.offsetX, e.offsetY, e.offsetZ);
        }
        eye = ea; at = eb;
        if (sh.frames > 0) {
            int m = sh.mode == 0 ? 0 : sh.mode == 1 ? 1 : 2;
            GameCamera_SetMode(cam, 4, 0);
            cam->S4(m); cam->S3(sh.frames); cam->Pa(eye); cam->Pb(at); cam->Pc(ta); cam->Pd(tb);
            GameCamera_ClearMove(cam);
        }
        GameCamera_SetRoll(cam, k0.cameraRoll);
    }
    cam->f340 = eye; cam->target = at;
    cam->f410++;
}
