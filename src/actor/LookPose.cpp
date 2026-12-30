#include "game/unsized.h"
#include "game/look_pose.h"
#include "game/libc_funcs.h"
#include "game/look_pose_funcs.h"
#include "game/mem_funcs.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern int g_LookPoseIdsA[UNSIZED];
extern int g_LookPoseIdsB[UNSIZED];
}

struct LookParams {
    float f0, f4, f8;
    int fC, f10;
};

extern "C" LookParams *LookParams_Ctor(LookParams *params)
{
    params->f0 = 0.0f;
    params->f4 = 0.3f;
    params->f8 = 0.0f;
    params->fC = 0;
    params->f10 = 1;
    return params;
}

LookPose *LookPose_Ctor(LookPose *pose)
{
    pose->id = -1;
    Mat4 *current1 = &pose->current[1];
    Mat4 *current2 = &pose->current[2];
    Mat4 *base0 = &pose->base[0];
    Mat4 *base1 = &pose->base[1];
    Mat4 *base2 = &pose->base[2];
    pose->active = 0;
    Vfpu_Mat4Identity(&pose->current[0]);
    Vfpu_Mat4Identity(current1);
    Vfpu_Mat4Identity(current2);
    Vfpu_Mat4Identity(base0);
    Vfpu_Mat4Identity(base1);
    Vfpu_Mat4Identity(base2);
    return pose;
}

void LookPose_Dtor(LookPose *pose, int flags)
{
    if (pose && (flags & 1))
        Mem_Free(pose);
}

void LookPose_Set(LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third)
{
    memcpy(&pose->base[0], first, sizeof(Mat4));
    memcpy(&pose->base[1], second, sizeof(Mat4));
    memcpy(&pose->base[2], third, sizeof(Mat4));
    memcpy(&pose->current[0], first, sizeof(Mat4));
    memcpy(&pose->current[1], second, sizeof(Mat4));
    memcpy(&pose->current[2], third, sizeof(Mat4));
    pose->active = 1;
}

inline void SetCurrent(LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third)
{
    memcpy(&pose->current[0], first, sizeof(Mat4));
    memcpy(&pose->current[1], second, sizeof(Mat4));
    memcpy(&pose->current[2], third, sizeof(Mat4));
}

inline void SetBase(LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third)
{
    memcpy(&pose->base[0], first, sizeof(Mat4));
    memcpy(&pose->base[1], second, sizeof(Mat4));
    memcpy(&pose->base[2], third, sizeof(Mat4));
}

inline int IsPlainMotion(int id)
{
    int plain = 1;
    for (unsigned int i = 0; i < 6; i++)
        if (g_LookPoseIdsA[i] == id) {
            plain = 0;
            break;
        }
    for (unsigned int i = 0; i < 3; i++)
        if (g_LookPoseIdsB[i] == id) {
            plain = 0;
            break;
        }
    return plain;
}

inline void FindId(const int *ids, unsigned int count, int id, int &found)
{
    for (unsigned int i = 0; i < count; i++)
        if (id == ids[i]) {
            found = 1;
            break;
        }
}

bool LookPose_Update(
    LookPose *pose, const Mat4 *first, const Mat4 *second, const Mat4 *third, int id, unsigned char force)
{
    if (id < 0)
        return 0;
    if (force) {
        if (IsPlainMotion(id) == 1) {
            SetCurrent(pose, first, second, third);
            SetBase(pose, first, second, third);
        }
    }
    int previous = pose->id;
    if (previous < 0) {
        if (IsPlainMotion(id) != 1)
            return 0;
        SetCurrent(pose, first, second, third);
        SetBase(pose, first, second, third);
        pose->id = id;
        return 1;
    }
    int isA = 0, wasA = 0;
    FindId(g_LookPoseIdsA, 6, id, isA);
    FindId(g_LookPoseIdsA, 6, previous, wasA);
    if (isA == 1 && wasA == 0) {
        SetCurrent(pose, first, second, third);
        pose->id = id;
        return 1;
    }
    if (isA == 0 && wasA == 1) {
        SetCurrent(pose, &pose->base[0], &pose->base[1], &pose->base[2]);
        return 1;
    }
    int isB = 0, wasB = 0;
    FindId(g_LookPoseIdsB, 3, id, isB);
    FindId(g_LookPoseIdsB, 3, previous, wasB);
    if (isB == 1 && wasB == 0) {
        SetCurrent(pose, first, second, third);
        pose->id = id;
        return 1;
    }
    if (isB == 0 && wasB == 1) {
        SetCurrent(pose, &pose->base[0], &pose->base[1], &pose->base[2]);
        return 1;
    }
    return 0;
}
