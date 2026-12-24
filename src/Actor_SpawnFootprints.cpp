#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"
struct Mat { Vec4A x, y, z, w; };

extern "C" { void *BgField_Get(void); int BgField_IsHidden(void *); int Chara_GetKind(Actor *); int Event_IsActive(void); void Actor_GetPos(Actor *, Vec3A *); int Field_HasFlag(int); int BgField_CheckCurrentWalkable(Vec3A *); void Model_GetWorldMatrixById(ActorModel *, int, Mat *); int Flag_Get(int); void Vfpu_Mat4Identity(Mat *); int Footstep_GetEffectId(void); float sceVfpuScalarAtan2(float, float); float Vec3_GetPitch(Vec3A *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); float Actor_GetYaw(Actor *); void Vfpu_Mat4Mul(Mat *, Mat *, Mat *); void Actor_SpawnStepEffect(Actor *, Mat *); extern char D_2002050[], D_200206E[]; }
inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline bool Room(GameState *s) { return s->area != 0x9C && s->area != 0x9D; }
extern "C" void Actor_SpawnFootprints(Actor *actor, int air, bool on)
{
    bool fld = true, hit = false, chr = true;
    Vec3A pos;
    Mat bone;
    Vec4A p;
    Mat m, r;
    Vec3A n;
    if (!on)
        return;
    if (actor->stateFlags & 0x10000)
        return;
    void *bg = BgField_Get();
    if (bg && BgField_IsHidden(bg))
        return;
    if (((*(int *)&g_GameState.flags) & 0x40) && Chara_GetKind(actor) == 2)
        return;
    if (!Event_IsActive() && actor->kind >= 4)
        chr = false;
    Actor_GetPos(actor, &pos);
    if (Field_HasFlag(0x200))
        fld = false;
    if (!BgField_CheckCurrentWalkable(&pos))
        hit = Room(&g_GameState);
    for (int i = 0; i < 2; i++) {
        if (!on)
            continue;
        switch (i) {
        case 0:
            Model_GetWorldMatrixById(&actor->resource, 0x10, &bone);
            break;
        case 1:
            Model_GetWorldMatrixById(&actor->resource, 0x13, &bone);
            break;
        }
        float lim, zh;
        zh = pos.y - bone.w.y + *(float *)&actor->footRestHeight;
        lim = 0.025f;
        zh = Fabs(zh);
        if (Flag_Get(0x62))
            lim = 0.0125f;
        else if (Flag_Get(0x7E)) {
            if (i == 0) {
                if (actor->id == 0)
                    lim = 0.0015f;
                else
                    lim = 0.005f;
            } else {
                if (actor->id == 0)
                    lim = 0.003f;
                else
                    lim = 0.005f;
            }
        }
        if (lim > zh) {
            if (chr && !actor->footprintDelay && ((*(int *)&g_GameState.flags) & 0x40) && fld) {
                if (air || (actor->onGround && !hit)) {
                    Vfpu_Mat4Identity(&m);
                    if (actor->onGround) {
                        int ok = 1;
                        int id = Footstep_GetEffectId();
                        if (id == 0x2002050 || id == 0x200206E)
                            ok = 0;
                        if (!air) {
                            n.x = actor->groundNormal.x;
                            n.y = actor->groundNormal.y;
                            n.z = actor->groundNormal.z;
                            if (!ok && (n.y >= 0.9995f && n.y <= 1.0005f))
                                n.x = n.z = 0.0f;
                            float yaw = sceVfpuScalarAtan2(n.x, n.z);
                            sceVfpuMatrix4RotX(&m, &m, Vec3_GetPitch(&n) + 1.5707964f);
                            sceVfpuMatrix4RotY(&m, &m, yaw);
                        }
                        p.x = bone.w.x;
                        p.y = bone.w.y;
                        p.z = bone.w.z;
                        p.w = 1.0f;
                        func_08998CAC(&m, &m, &p);
                        m.w.y = actor->position.y + 0.01f;
                        if (!air && ok) {
                            Vfpu_Mat4Identity(&r);
                            sceVfpuMatrix4RotY(&r, &r, Actor_GetYaw(actor));
                            Vfpu_Mat4Mul(&m, &m, &r);
                        }
                    } else {
                        m.w.x = actor->position.x;
                        m.w.y = actor->position.y;
                        m.w.z = actor->position.z;
                    }
                    if (!(actor->assetFlags & 4))
                        Actor_SpawnStepEffect(actor, &m);
                }
            }
        }
    next:
        ;
    }
}
