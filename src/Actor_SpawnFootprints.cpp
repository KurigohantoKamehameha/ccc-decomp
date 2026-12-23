#include "game/vec.h"
#include "game/actor.h"
struct Mat { Vec4A x, y, z, w; };
struct State { int f0, f4; char p8[0x14]; int f1C; };

extern "C" { extern State g_GameState; void *BgField_Get(void); int BgField_IsHidden(void *); int Chara_GetKind(Actor *); int Event_IsActive(void); void Actor_GetPos(Actor *, Vec3A *); int Field_HasFlag(int); int BgField_CheckCurrentWalkable(Vec3A *); void Model_GetWorldMatrixById(ActorModel *, int, Mat *); int Flag_Get(int); void Vfpu_Mat4Identity(Mat *); int Footstep_GetEffectId(void); float sceVfpuScalarAtan2(float, float); float Vec3_GetPitch(Vec3A *); void sceVfpuMatrix4RotX(Mat *, Mat *, float); void sceVfpuMatrix4RotY(Mat *, Mat *, float); void func_08998CAC(Mat *, Mat *, Vec4A *); float Actor_GetYaw(Actor *); void Vfpu_Mat4Mul(Mat *, Mat *, Mat *); void Actor_SpawnStepEffect(Actor *, Mat *); extern char D_2002050[], D_200206E[]; }
inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline bool Room(State *s) { return s->f1C != 0x9C && s->f1C != 0x9D; }
extern "C" void Actor_SpawnFootprints(Actor *a, int air, bool on)
{
    bool fld = true, hit = false, chr = true;
    Vec3A pos;
    Mat bone;
    Vec4A p;
    Mat m, r;
    Vec3A n;
    if (!on)
        return;
    if (a->stateFlags & 0x10000)
        return;
    void *bg = BgField_Get();
    if (bg && BgField_IsHidden(bg))
        return;
    if ((g_GameState.f4 & 0x40) && Chara_GetKind(a) == 2)
        return;
    if (!Event_IsActive() && a->kind >= 4)
        chr = false;
    Actor_GetPos(a, &pos);
    if (Field_HasFlag(0x200))
        fld = false;
    if (!BgField_CheckCurrentWalkable(&pos))
        hit = Room(&g_GameState);
    for (int i = 0; i < 2; i++) {
        if (!on)
            continue;
        switch (i) {
        case 0:
            Model_GetWorldMatrixById(&a->resource, 0x10, &bone);
            break;
        case 1:
            Model_GetWorldMatrixById(&a->resource, 0x13, &bone);
            break;
        }
        float lim, zh;
        zh = pos.y - bone.w.y + *(float *)&a->fA90;
        lim = 0.025f;
        zh = Fabs(zh);
        if (Flag_Get(0x62))
            lim = 0.0125f;
        else if (Flag_Get(0x7E)) {
            if (i == 0) {
                if (a->id == 0)
                    lim = 0.0015f;
                else
                    lim = 0.005f;
            } else {
                if (a->id == 0)
                    lim = 0.003f;
                else
                    lim = 0.005f;
            }
        }
        if (lim > zh) {
            if (chr && !a->f958 && (g_GameState.f4 & 0x40) && fld) {
                if (air || (a->onGround && !hit)) {
                    Vfpu_Mat4Identity(&m);
                    if (a->onGround) {
                        int ok = 1;
                        int id = Footstep_GetEffectId();
                        if (id == 0x2002050 || id == 0x200206E)
                            ok = 0;
                        if (!air) {
                            n.x = a->groundNormal.x;
                            n.y = a->groundNormal.y;
                            n.z = a->groundNormal.z;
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
                        m.w.y = a->position.y + 0.01f;
                        if (!air && ok) {
                            Vfpu_Mat4Identity(&r);
                            sceVfpuMatrix4RotY(&r, &r, Actor_GetYaw(a));
                            Vfpu_Mat4Mul(&m, &m, &r);
                        }
                    } else {
                        m.w.x = a->position.x;
                        m.w.y = a->position.y;
                        m.w.z = a->position.z;
                    }
                    if (!(a->f20 & 4))
                        Actor_SpawnStepEffect(a, &m);
                }
            }
        }
    next:
        ;
    }
}
