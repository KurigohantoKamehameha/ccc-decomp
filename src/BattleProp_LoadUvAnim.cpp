#include "game/battle_prop.h"
#include "game/battle_prop_funcs.h"
#include "game/model_funcs.h"
#include "game/uv_anim_data_funcs.h"

int BattleProp_LoadUvAnim(BattleProp *prop, int file)
{
    if (file == 0)
        return 0;
    if (prop->model == 0)
        return 0;
    UvAnimData_LoadFileMode4((UvAnimData *)prop->model->uvAnim, (char *)file);
    Model_SetUvAnim((Model *)prop->model->models, (int *)prop->model->uvAnim);
    return 1;
}
