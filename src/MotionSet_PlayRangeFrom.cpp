#include "game/motion_set.h"
#include "game/motion.h"
#include "game/model_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/uv_anim_pak_funcs.h"

extern "C" {
struct Group {
    int f0;
    struct Motion *items;
    int count;
};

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
            Model_EnableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, 0xD);
        } else {
            Model_DisableBoneOffsets((Model *)motionSet->model);
            Model_SetRootMode((Model *)motionSet->model, -1);
        }
        Model_ClearMotions((Model *)motionSet->model);
        Model_AddMotion((Model *)motionSet->model, found);
        Model_PlayMotionRange((Model *)motionSet->model, 1, id, flag5 != 0, (motionSet->flags & 4) != 0, f12, f13, f14, f15);
        if (motionSet->uvAnims)
            goto do_fc;
        goto do_clear;
    }
    return ret;
do_fc:
    UvAnimPak_Play(motionSet->uvAnims, (Model *)motionSet->model, id, f12);
do_clear:
    motionSet->flags &= ~2;
    return ret;
}
}
