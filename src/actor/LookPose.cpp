#include "game/look_pose.h"
#include "game/libc_funcs.h"
#include "game/look_pose_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int g_LookPoseIdsA[1];
extern int g_LookPoseIdsB[1];
}

struct S1 {
    float binder;
    float work;
    float workSize;
    int bindId;
    int f10;
};

extern "C" {
extern S1 *func_0881037C(S1 *p0)
{
    p0->binder = 0.0f;
    p0->work = 0.30000001192092896f;
    p0->workSize = 0.0f;
    p0->bindId = 0;
    p0->f10 = 1;
    return p0;
}
}

LookPose *LookPose_Ctor(LookPose *state)
{
    state->id = -1;

    Mat44 *b = ((Mat44 *)&state->current[1]);
    Mat44 *c = ((Mat44 *)&state->current[2]);
    Mat44 *d = ((Mat44 *)&state->base);
    Mat44 *e = ((Mat44 *)&state->base[1]);
    Mat44 *f = ((Mat44 *)&state->base[2]);
    state->active = 0;
    Vfpu_Mat4Identity(((Mat44 *)&state->current));
    Vfpu_Mat4Identity(b);
    Vfpu_Mat4Identity(c);
    Vfpu_Mat4Identity(d);
    Vfpu_Mat4Identity(e);
    Vfpu_Mat4Identity(f);
    return state;
}

void LookPose_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

int LookPose_Set(LookPose *pose, int p1, int p2, int p3)
{
    memcpy(((char *)&pose->base), (const void *)p1, 0x40);
    memcpy(((char *)&pose->base[1]), (const void *)p2, 0x40);
    memcpy(((char *)&pose->base[2]), (const void *)p3, 0x40);
    memcpy((void *)pose, (const void *)p1, 0x40);
    memcpy(((char *)&pose->current[1]), (const void *)p2, 0x40);
    int result = (int)memcpy(((char *)&pose->current[2]), (const void *)p3, 0x40);
    pose->active = 1;
    return result;
}

bool LookPose_Update(LookPose *pose, Mat4 *a, Mat4 *b, Mat4 *c, int id, unsigned char force)
{
    if (id < 0)
        return 0;
    if (force) {
        int ok = 1;
        for (unsigned int i = 0; i < 6; i++)
            if (g_LookPoseIdsA[i] == id) {
                ok = 0;
                break;
            }
        for (unsigned int i = 0; i < 3; i++)
            if (g_LookPoseIdsB[i] == id) {
                ok = 0;
                break;
            }
        if (ok == 1) {
            memcpy(&pose->current[0], a, 0x40);
            memcpy(&pose->current[1], b, 0x40);
            memcpy(&pose->current[2], c, 0x40);
            memcpy(&pose->current[3], a, 0x40);
            memcpy(&pose->current[4], b, 0x40);
            memcpy(&pose->current[5], c, 0x40);
        }
    }
    int cur = pose->id;
    if (cur < 0) {
        int ok = 1;
        for (unsigned int i = 0; i < 6; i++)
            if (g_LookPoseIdsA[i] == id) {
                ok = 0;
                break;
            }
        for (unsigned int i = 0; i < 3; i++)
            if (g_LookPoseIdsB[i] == id) {
                ok = 0;
                break;
            }
        if (ok != 1)
            return 0;
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        memcpy(&pose->current[3], a, 0x40);
        memcpy(&pose->current[4], b, 0x40);
        memcpy(&pose->current[5], c, 0x40);
        pose->id = id;
        return 1;
    }
    int hit = 0, old = 0;
    for (unsigned int i = 0; i < 6; i++)
        if (id == g_LookPoseIdsA[i]) {
            hit = 1;
            break;
        }
    for (unsigned int i = 0; i < 6; i++)
        if (cur == g_LookPoseIdsA[i]) {
            old = 1;
            break;
        }
    if (hit == 1 && old == 0) {
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        pose->id = id;
        return 1;
    }
    if (hit == 0 && old == 1) {
        memcpy(&pose->current[0], &pose->current[3], 0x40);
        memcpy(&pose->current[1], &pose->current[4], 0x40);
        memcpy(&pose->current[2], &pose->current[5], 0x40);
        return 1;
    }
    int hit2 = 0, old2 = 0;
    for (unsigned int i = 0; i < 3; i++)
        if (id == g_LookPoseIdsB[i]) {
            hit2 = 1;
            break;
        }
    for (unsigned int i = 0; i < 3; i++)
        if (cur == g_LookPoseIdsB[i]) {
            old2 = 1;
            break;
        }
    if (hit2 == 1 && old2 == 0) {
        memcpy(&pose->current[0], a, 0x40);
        memcpy(&pose->current[1], b, 0x40);
        memcpy(&pose->current[2], c, 0x40);
        pose->id = id;
        return 1;
    }
    if (hit2 == 0 && old2 == 1) {
        memcpy(&pose->current[0], &pose->current[3], 0x40);
        memcpy(&pose->current[1], &pose->current[4], 0x40);
        memcpy(&pose->current[2], &pose->current[5], 0x40);
        return 1;
    }
    return 0;
}
