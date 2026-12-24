#include "game/battle_prop.h"

extern "C" int UvAnimData_LoadFileMode4(void *, int, int);
extern "C" int Model_SetUvAnim(void *, void *);

extern "C" int BattleProp_LoadUvAnim(BattleProp *prop, int file)
{
    if (file == 0)
        return 0;
    if (prop->model == 0)
        return 0;
    UvAnimData_LoadFileMode4(prop->model->uvAnim, file, file);
    Model_SetUvAnim(prop->model->models, prop->model->uvAnim);
    return 1;
}
