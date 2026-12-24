#include "game/battle_prop.h"

int MotionPak_Release();
int Model_RemoveMotion();

void BattleProp_FreeMotions(BattleProp *prop)
{
    int i;
    if (prop->model && prop->motions) {
        for (i = 0; i < prop->motions->count; i++)
            Model_RemoveMotion(prop->model->models, (char *)prop->motions->motions + i * 8);
        MotionPak_Release();
    }
}
