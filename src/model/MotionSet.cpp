#include "game/ref.h"
#include "game/addr.h"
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
        motionSet->paks = (REF(void) *)Heap3_NewArrayTagged(count * 4, 1);
    } else {
        motionSet = (MotionSet *)Mem_New(sizeof(MotionSet));
        motionSet->paks = (REF(void) *)Mem_NewArray(count * 4);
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

void MotionSet_SetPak(MotionSet *motionSet, int i, Addr pak)
{
    ((int *)motionSet->paks)[i] = pak;
}

void MotionSet_SetUvAnims(MotionSet *motionSet, Addr uvAnims)
{
    motionSet->uvAnims = (void *)uvAnims;
}

int MotionSet_PlayFrom(
    MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int useBoneOffsets, float startTime)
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
        // The search leaves i one past the end, so for a given idx this means pak 0 or 1.
        if (i == 2 || i == 3 || useBoneOffsets) {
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

int MotionSet_PlayRangeFrom(MotionSet *motionSet, MotionSet *table, int idx, int id, int unused4, int loop,
    int useBoneOffsets, float start, float last, float speed, float blend)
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
        // The search leaves i one past the end, so for a given idx this means pak 0 or 1.
        if (i == 2 || i == 3 || useBoneOffsets) {
            Model_EnableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, 0xD);
        } else {
            Model_DisableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, -1);
        }
        Model_ClearMotions((Model *)motionSet->model);
        Model_AddMotion((Model *)motionSet->model, found);
        Model_PlayMotionRange((Model *)motionSet->model, 1, id, loop != 0, (motionSet->flags & MOTION_SET_FADE) != 0,
            start, last, speed, blend);
        if (motionSet->uvAnims)
            goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(motionSet->uvAnims, (Model *)motionSet->model, id, start);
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

void MotionSet_Play(Addr motionSet, int idx, int id, int unused4, int useBoneOffsets, float startTime)
{
    MotionSet_PlayFrom((MotionSet *)motionSet, (MotionSet *)motionSet, idx, id, unused4, useBoneOffsets, startTime);
}

void MotionSet_PlayRange(MotionSet *motionSet, int idx, int id, int unused4, int loop, int useBoneOffsets, float start,
    float last, float speed, float blend)
{
    MotionSet_PlayRangeFrom(motionSet, motionSet, idx, id, unused4, loop, useBoneOffsets, start, last, speed, blend);
}
