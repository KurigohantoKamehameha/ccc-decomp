#include "game/actor.h"
#include "game/mat4_axes.h"
#include "game/save.h"

extern "C" {
void *BgField_Get(void);
int BgField_IsHidden(void *);
int Chara_GetKind(Actor *);
int Event_IsActive(void);
void Actor_GetPos(Actor *, Vec3A *);
int Field_HasFlag(int);
int BgField_CheckCurrentWalkable(Vec3A *);
void Model_GetWorldMatrixById(Model *, int, Mat4Axes *);
int Flag_Get(int);
void Vfpu_Mat4Identity(Mat4Axes *);
int Footstep_GetEffectId(void);
float sceVfpuScalarAtan2(float, float);
float Vec3_GetPitch(Vec3A *);
void sceVfpuMatrix4RotX(Mat4Axes *, Mat4Axes *, float);
void sceVfpuMatrix4RotY(Mat4Axes *, Mat4Axes *, float);
void Vfpu_Mat4Translate(Mat4Axes *, Mat4Axes *, Vec4A *);
float Actor_GetYaw(Actor *);
void Vfpu_Mat4Mul(Mat4Axes *, Mat4Axes *, Mat4Axes *);
void Actor_SpawnStepEffect(Actor *, Mat4Axes *);
}

inline float Fabs(float v) { return __builtin_allegrex_abs_s(v); }
inline bool LeavesFootprints(GameState *s) { return s->area != 0x9C && s->area != 0x9D; }
extern "C" void Actor_SpawnFootprints(Actor *actor, int air, bool step)
{
    bool allowed = true, blocked = false, visible = true;
    Vec3A pos;
    Mat4Axes bone;
    Vec4A base;
    Mat4Axes matrix, turn;
    Vec3A normal;
    if (!step)
        return;
    if (actor->stateFlags & ACTOR_STATE_INVISIBLE)
        return;
    void *bg = BgField_Get();
    if (bg && BgField_IsHidden(bg))
        return;
    if ((g_GameState.flags & 0x40) && Chara_GetKind(actor) == 2)
        return;
    if (!Event_IsActive() && actor->kind >= 4)
        visible = false;
    Actor_GetPos(actor, &pos);
    if (Field_HasFlag(0x200))
        allowed = false;
    if (!BgField_CheckCurrentWalkable(&pos))
        blocked = LeavesFootprints(&g_GameState);
    for (int i = 0; i < 2; i++) {
        if (!step)
            continue;
        switch (i) {
        case 0:
            Model_GetWorldMatrixById(&actor->model, 0x10, &bone);
            break;
        case 1:
            Model_GetWorldMatrixById(&actor->model, 0x13, &bone);
            break;
        }
        float limit, offset;
        offset = pos.y - bone.pos.y + actor->footRestHeight;
        limit = 0.025f;
        offset = Fabs(offset);
        if (Flag_Get(0x62))
            limit = 0.0125f;
        else if (Flag_Get(0x7E)) {
            if (i == 0) {
                if (actor->id == 0)
                    limit = 0.0015f;
                else
                    limit = 0.005f;
            } else {
                if (actor->id == 0)
                    limit = 0.003f;
                else
                    limit = 0.005f;
            }
        }
        if (limit <= offset)
            continue;
        if (visible && !actor->footprintDelay && (g_GameState.flags & 0x40) && allowed) {
            if (air || (actor->onGround && !blocked)) {
                Vfpu_Mat4Identity(&matrix);
                if (actor->onGround) {
                    int aligned = 1;
                    int id = Footstep_GetEffectId();
                    if (id == 0x2002050 || id == 0x200206E)
                        aligned = 0;
                    if (!air) {
                        normal.x = actor->groundNormal.x;
                        normal.y = actor->groundNormal.y;
                        normal.z = actor->groundNormal.z;
                        if (!aligned && (normal.y >= 0.9995f && normal.y <= 1.0005f))
                            normal.x = normal.z = 0.0f;
                        float yaw = sceVfpuScalarAtan2(normal.x, normal.z);
                        sceVfpuMatrix4RotX(&matrix, &matrix, Vec3_GetPitch(&normal) + 1.5707964f);
                        sceVfpuMatrix4RotY(&matrix, &matrix, yaw);
                    }
                    base.x = bone.pos.x;
                    base.y = bone.pos.y;
                    base.z = bone.pos.z;
                    base.w = 1.0f;
                    Vfpu_Mat4Translate(&matrix, &matrix, &base);
                    matrix.pos.y = actor->position.y + 0.01f;
                    if (!air && aligned) {
                        Vfpu_Mat4Identity(&turn);
                        sceVfpuMatrix4RotY(&turn, &turn, Actor_GetYaw(actor));
                        Vfpu_Mat4Mul(&matrix, &matrix, &turn);
                    }
                } else {
                    matrix.pos.x = actor->position.x;
                    matrix.pos.y = actor->position.y;
                    matrix.pos.z = actor->position.z;
                }
                if (!(actor->assetFlags & ACTOR_ASSET_NO_FOOTPRINTS))
                    Actor_SpawnStepEffect(actor, &matrix);
            }
        }
    }
}
