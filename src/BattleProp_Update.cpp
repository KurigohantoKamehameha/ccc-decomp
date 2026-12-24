#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/model_funcs.h"

extern "C" {
typedef struct Info
{
    char *items;
    char pad[0x490];
    int count;
} Info;

void BattleProp_Update(BattleProp *prop)
{
    Info *info = (Info *)prop->model;
    if (info) {
        int i = 0, offset = 0;
        for (; i < info->count; ++i, offset += 0x240) {
            void *item = info->items + offset;
            if (item) {
                Model_Update((Model *)item);
                info = (Info *)prop->model;
            }
        }
        if (prop->motions && prop->motionIndex >= 0 && Model_IsMotionDone((Model *)info->items)) {
            int next = prop->motionIndex + 1;
            int count = prop->motions->count;
            prop->motionIndex = next;
            if (next >= count) {
                prop->motionIndex = -1;
                BattleProp_ResetMotion((BattleProp **)prop);
            } else
                BattleProp_PlayNextMotion(prop, prop->motionIndex, 0);
        }
        prop->updated = 1;
    }
}
}
