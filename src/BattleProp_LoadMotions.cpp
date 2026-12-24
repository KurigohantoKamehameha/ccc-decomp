#include "game/battle_prop.h"

extern "C" {
MotionPak *MotionPak_Load(int, char);
void Model_AddMotion(void *, void *);

int BattleProp_LoadMotions(BattleProp *prop, int file)
{
    int i;
    if (file) {
        prop->motions = MotionPak_Load(file, 0);
        if (prop->model && prop->motions) {
            for (i = 0; i < prop->motions->count; i++)
                Model_AddMotion(prop->model->models, (char *)prop->motions->motions + i * 8);
            return 1;
        }
    }
    return 0;
}
}
