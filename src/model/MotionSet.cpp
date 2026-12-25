#include "game/motion_set.h"
#include "game/heap3_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/motion.h"
#include "game/motion_data.h"
#include "game/motion_funcs.h"
#include "game/motion_pak.h"
#include "game/motion_set_funcs.h"
#include "game/uv_anim_pak_funcs.h"

MotionSet *MotionSet_New(Model *owner, int count, unsigned char pooled)
{
    MotionSet *motionSet;
    int i;
    if (pooled) {
        motionSet = (MotionSet *)Heap3_NewTagged(sizeof(MotionSet), 1);
        motionSet->paks = (void **)Heap3_NewArrayTagged(count * 4, 1);
    } else {
        motionSet = (MotionSet *)Mem_New(sizeof(MotionSet));
        motionSet->paks = (void **)Mem_NewArray(count * 4);
    }
    motionSet->model = (void *)owner;
    motionSet->flags = 0;
    motionSet->count = count;
    motionSet->uvAnims = 0;
    for (i = 0; i < count; i++)
        motionSet->paks[i] = 0;
    return motionSet;
}

void MotionSet_Delete(MotionSet *motionSet)
{
    if (motionSet) {
        if (motionSet->paks)
            Mem_FreeHeap3(motionSet->paks);
        Mem_Free(motionSet);
    }
}

void MotionSet_SetPak(MotionSet *motionSet, int i, int pak)
{
    ((int *)motionSet->paks)[i] = pak;
}

void MotionSet_SetUvAnims(MotionSet *motionSet, int uvAnims)
{
    motionSet->uvAnims = (void *)uvAnims;
}

int MotionSet_PlayFrom(MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int flag5, float startTime)
{
    Motion *found = 0;
    int ret;
    int i, end;
    if (!motionSet || !table)
        return 0;
    ret = 1;
    if (idx == -1) {
        i = 0;
        end = table->count;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        MotionPak *group = (MotionPak *)table->paks[i];
        if (group) {
            int j;
            for (j = 0; j < group->count; j++) {
                Motion *motion = &group->motions[j];
                if (motion->id == id) {
                    found = motion;
                    i = end;
                    break;
                }
            }
        }
    }
    if (found) {
        if (i == 2 || i == 3 || flag5) {
            Model_EnableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, 0xD);
        } else {
            Model_DisableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, -1);
        }
        Model_ClearMotions((Model *)motionSet->model);
        Model_AddMotion((Model *)motionSet->model, found);
        Model_PlayMotion((Model *)motionSet->model, 0, 0, motionSet->flags & MOTION_SET_LOOP,
            (motionSet->flags & MOTION_SET_FADE) != 0, startTime);
        if (motionSet->uvAnims)
            goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(motionSet->uvAnims, (Model *)motionSet->model, id, startTime);
do_clear:
    motionSet->flags &= ~MOTION_SET_DONE;
    return ret;
}

int MotionSet_PlayRangeFrom(MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int flag5, int flag6,
    float f12, float f13, float f14, float f15)
{
    Motion *found = 0;
    int ret;
    int i, end;
    if (!motionSet || !table)
        return 0;
    ret = 1;
    if (idx == -1) {
        i = 0;
        end = table->count;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        MotionPak *group = (MotionPak *)table->paks[i];
        if (group) {
            int j;
            for (j = 0; j < group->count; j++) {
                Motion *motion = &group->motions[j];
                if (motion->id == id) {
                    found = motion;
                    i = end;
                    break;
                }
            }
        }
    }
    if (found) {
        if (i == 2 || i == 3 || flag6) {
            Model_EnableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, 0xD);
        } else {
            Model_DisableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, -1);
        }
        Model_ClearMotions((Model *)motionSet->model);
        Model_AddMotion((Model *)motionSet->model, found);
        Model_PlayMotionRange((Model *)motionSet->model, 1, id, flag5 != 0, (motionSet->flags & MOTION_SET_FADE) != 0,
            f12, f13, f14, f15);
        if (motionSet->uvAnims)
            goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(motionSet->uvAnims, (Model *)motionSet->model, id, f12);
do_clear:
    motionSet->flags &= ~MOTION_SET_DONE;
    return ret;
}

void MotionSet_Update(MotionSet *motionSet, int advanceOnly)
{
    if (advanceOnly)
        Model_AdvanceMotion((Model *)motionSet->model);
    else
        Model_UpdateMotion((Model *)motionSet->model);
    if (Model_IsMotionDone((Model *)motionSet->model))
        motionSet->flags |= MOTION_SET_DONE;
}

float MotionSet_GetLength(MotionSet *motionSet, int idx, int id)
{
    Motion *found = 0;
    int i, j, end;
    if (idx == -1) {
        i = 0;
        end = motionSet->count;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        MotionPak *paks = (MotionPak *)motionSet->paks[i];
        if (paks == 0)
            continue;
        for (j = 0; j < paks->count; j++) {
            Motion *motion = &paks->motions[j];
            if (motion->id == id) {
                found = motion;
                break;
            }
        }
    }
    if (found == 0)
        goto none;
    return Motion_GetLength(found);
none:
    return 0.0f;
}

void MotionSet_Play(int a, int b, int c, int d, int e, float arg5)
{
    MotionSet_PlayFrom((MotionSet *)a, (MotionSet *)a, b, c, d, e, arg5);
}

void MotionSet_PlayRange(
    MotionSet *motionSet, int b, int c, int d, int e, int f, float arg6, float arg7, float arg8, float arg9)
{
    MotionSet_PlayRangeFrom(motionSet, motionSet, b, c, d, e, f, arg6, arg7, arg8, arg9);
}
