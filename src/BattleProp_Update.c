#include "game/battle_prop.h"

typedef struct {
    char *items;
    char pad[0x490];
    int count;
} Info;
typedef struct {
    int f0, f4, count;
} List;

extern void Model_Update(void *), BattleProp_ResetMotion(BattleProp *), BattleProp_PlayNextMotion(BattleProp *, int, void *);
extern int Model_IsMotionDone(void *);
void BattleProp_Update(BattleProp *s)
{
    Info *info = s->model;
    if (info) {
        int i = 0, offset = 0;
        for (; i < info->count; ++i, offset += 0x240) {
            void *item = info->items + offset;
            if (item) {
                Model_Update(item);
                info = s->model;
            }
        }
        if (s->motions && s->motionIndex >= 0 && Model_IsMotionDone(info->items)) {
            int next = s->motionIndex + 1;
            int count = s->motions->count;
            s->motionIndex = next;
            if (next >= count) {
                s->motionIndex = -1;
                BattleProp_ResetMotion(s);
            } else
                BattleProp_PlayNextMotion(s, s->motionIndex, 0);
        }
        s->updated = 1;
    }
}
