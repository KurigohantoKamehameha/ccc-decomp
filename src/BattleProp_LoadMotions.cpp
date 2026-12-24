#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/model_funcs.h"

extern "C" {
MotionPak *MotionPak_Load(int, char);

int BattleProp_LoadMotions(BattleProp *prop, int file)
{
    int i;
    if (file) {
        prop->motions = MotionPak_Load(file, 0);
        if (prop->model && prop->motions) {
            for (i = 0; i < prop->motions->count; i++)
                Model_AddMotion((Model *)prop->model->models, (Motion *)((char *)prop->motions->motions + i * 8));
            return 1;
        }
    }
    return 0;
}
}
