#include "game/battle.h"
#include "game/battle_camera.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" int CamBank_Find(int, int);

struct BattleUnitView : BattleUnit {
    int Model() const { return camBank; }

    int Mot(int k) { return CamBank_Find(camBank, k); }
};

struct BattleView : Battle {
    void Mark(int a, int b, int c)
    {
        nextShotDelay = a;
        nextShotId = b;
        nextShotUnit = c;
    }

    int Kind(int i)
    {
        int *p = actions;
        return p[i];
    }
};
struct Camera;
extern "C" {

extern Camera *g_Camera;
bool BattleUnit_CheckCond(BattleUnitView *, int);
int CamBank_Find(int, int);
void BattleUnit_GetForward(BattleUnitView *, Pos3 *);
float Vec3_YawDiff(const Pos3 *, const Pos3 *);
void GameCamera_SetMode(Camera *, int, void *);
void BattleUnit_SetTurnTarget(BattleUnitView *, int, int);
void GameCamera_StartShot(Camera *, int);
void GameCamera_SetViewMode(Camera *, int, int);
void GameCamera_SetBattleMode(Camera *, int);
}

struct Camera {
    char p[0x48];
    int flags;
    char q[0x3F4];
    int shotPriority;
    char r[0x114];
    float camAnimTime;
    int camAnim;
    bool camAnimPaused, camAnimLoop;
    char t[0xE];
    Vec3W moveTarget;
    float moveYaw, moveScale;

    void Set(int id, bool a, const Vec3W &pos, float ang)
    {
        GameCamera_SetMode(this, 12, 0);
        camAnim = id;
        camAnimTime = 0.0f;
        camAnimPaused = false;
        camAnimLoop = a;
        moveTarget = pos;
        moveYaw = ang;
        moveScale = 1.0f;
        flags |= 0x20;
    }
};

extern "C" int BattleUnit_StartShot(BattleUnit *unit, int id, int pri, int c, int d)
{
    BattleView *b = ((BattleView *)Battle_Get());
    if (b) {
        int k = b->Kind(b->actionIdx);
        if ((k == 0xB || k == 0xC) && ((k == 0xB && unit->side == 0) || (k == 0xC && unit->side == 1)))
            return 0;
    }
    int cur = g_Camera->shotPriority;
    int r = BattleUnit_CheckCond((BattleUnitView *)unit, c);
    if (cur == -1 || cur >= pri) {
        if (r) {
            g_Camera->shotPriority = pri;
            if (d) {
                Pos3 dir;
                Pos3 v(0.0f, 0.0f, 1.0f);
                Camera *cam = g_Camera;
                int n = CamBank_Find(unit->camBank, id);
                BattleUnit_GetForward((BattleUnitView *)unit, &dir);
                cam->Set(n, false, *(Vec3W *)&unit->position, Vec3_YawDiff(&v, &dir));
                if (unit->side >= 2)
                    BattleUnit_SetTurnTarget((BattleUnitView *)unit, 0, 0);
            } else {
                BattleView *q = ((BattleView *)Battle_Get());
                if (q) {
                    if (id != -1) {
                        BattleCameraShot rec = q->camera->shots[id];
                        if (rec.freezeFrames > 0) {
                            q->freezeFrames = rec.freezeFrames;
                            q->timeFlags |= 1;
                            int t = rec.delay;
                            int sd = unit->side;
                            q->nextShotDelay = t;
                            q->nextShotId = id;
                            q->nextShotUnit = sd;
                        } else {
                            q->shotUnit = unit;
                            if (id >= 0) {
                                GameCamera_SetMode(g_Camera, 7, 0);
                                GameCamera_StartShot(g_Camera, id);
                            } else {
                                GameCamera_SetMode(g_Camera, 2, 0);
                                GameCamera_SetViewMode(g_Camera, 1, 1);
                                GameCamera_SetBattleMode(g_Camera, 3);
                            }
                        }
                    } else {
                        GameCamera_SetMode(g_Camera, 2, 0);
                        GameCamera_SetViewMode(g_Camera, 1, 1);
                        GameCamera_SetBattleMode(g_Camera, 3);
                    }
                }
            }
        }
    }
    return r;
}
