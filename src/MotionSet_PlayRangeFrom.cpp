#include "game/motion_set.h"
#include "game/motion.h"

extern "C" {
struct Group {
    int f0;
    struct Motion *items;
    int count;
};

void Model_EnableBoneOffsets(void *);
void Model_SetRootMode(void *, int);
void Model_DisableBoneOffsets(void *);
void Model_ClearMotions(void *);
void Model_AddMotion(void *, struct Motion *);
void Model_PlayMotionRange(void *, int, int, unsigned char, unsigned char, float, float, float, float);
void UvAnimPak_Play(void *, void *, int, float);

int MotionSet_PlayRangeFrom(MotionSet *motionSet, MotionSet *tbl, int idx, int id, int unused4, int flag5, int flag6, float f12, float f13, float f14, float f15)
{
    struct Motion *found = 0;
    int ret;
    int i, end;
    if (!motionSet || !tbl)
        return 0;
    ret = 1;
    if (idx == -1) {
        i = 0;
        end = tbl->count;
    } else {
        i = idx;
        end = idx + 1;
    }
    for (; i < end; i++) {
        struct Group *g = (Group *)tbl->paks[i];
        if (g) {
            int j;
            for (j = 0; j < g->count; j++) {
                struct Motion *p = &g->items[j];
                if (p->id == id) {
                    found = p;
                    i = end;
                    break;
                }
            }
        }
    }
    if (found) {
        if (i == 2 || i == 3 || flag6) {
            Model_EnableBoneOffsets(motionSet->model);
            Model_SetRootMode(motionSet->model, 0xD);
        } else {
            Model_DisableBoneOffsets(motionSet->model);
            Model_SetRootMode(motionSet->model, -1);
        }
        Model_ClearMotions(motionSet->model);
        Model_AddMotion(motionSet->model, found);
        Model_PlayMotionRange(motionSet->model, 1, id, flag5 != 0, (motionSet->flags & 4) != 0, f12, f13, f14, f15);
        if (motionSet->uvAnims)
            goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(motionSet->uvAnims, motionSet->model, id, f12);
do_clear:
    motionSet->flags &= ~2;
    return ret;
}
}
