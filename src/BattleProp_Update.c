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
void BattleProp_Update(BattleProp *prop)
{
    Info *info = prop->model;
    if (info) {
        int i = 0, offset = 0;
        for (; i < info->count; ++i, offset += 0x240) {
            void *item = info->items + offset;
            if (item) {
                Model_Update(item);
                info = prop->model;
            }
        }
        if (prop->motions && prop->motionIndex >= 0 && Model_IsMotionDone(info->items)) {
            int next = prop->motionIndex + 1;
            int count = prop->motions->count;
            prop->motionIndex = next;
            if (next >= count) {
                prop->motionIndex = -1;
                BattleProp_ResetMotion(prop);
            } else
                BattleProp_PlayNextMotion(prop, prop->motionIndex, 0);
        }
        prop->updated = 1;
    }
}
