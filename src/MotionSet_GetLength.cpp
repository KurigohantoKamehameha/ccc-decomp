#include "game/motion_set.h"
#include "game/motion.h"
#include "game/motion_funcs.h"
#include "game/motion_set_funcs.h"

extern "C" {
typedef struct Grp {
    int pad;
    Motion *items;
    int n;
} Grp;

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
        Grp *g = (Grp *)motionSet->paks[i];
        if (g == 0)
            continue;
        for (j = 0; j < g->n; j++) {
            Motion *it = &g->items[j];
            if (it->id == id) {
                found = it;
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
}
