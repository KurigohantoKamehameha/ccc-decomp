#include "game/chara_id_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_param.h"
#include "game/master_param_funcs.h"
#include "game/master_param_globals.h"

extern "C" {
int memcpy(void *, int, int);
}

int MasterParam_Copy(void *arg0, int arg1)
{
    void *new_var;
    int new_var2;
    short temp_a0;
    memcpy(arg0, (new_var2 = (int)g_MasterParamTbl) + (arg1 * 0x12), 0x12);
    temp_a0 = *((short *)(((signed char *)arg0) + 4));
    new_var = arg0;
    *((short *)(((signed char *)new_var) + 0x14)) = temp_a0;
    *((short *)(((signed char *)arg0) + 0x12)) = temp_a0;
    return 1;
}

struct Param {
    short f0, a, b, c, f8, d, e, f, g, result;
};

struct State {
    Param *p;
    int id;
};

void MasterParam_CalcMaxMp(State *state, int arg1)
{
    State unused;
    State *pu = &unused;
    State local = *state;
    Param *param = local.p;
    if (param && !CharaId_Kind(local.id)) {
        param->result = (int)(param->b + (param->a * param->c) / 100.0f);
        if (param->d != -1 && param->e != -1) {
            EquipParam *equipParam = Equip_Find(param->d, param->e);
            if (equipParam)
                param->result += equipParam->maxMp != -1 ? equipParam->maxMp : 0;
        }
        if (param->f != -1 && param->g != -1) {
            EquipParam *equipParam = Equip_Find(param->f, param->g);
            if (equipParam)
                param->result += equipParam->maxMp != -1 ? equipParam->maxMp : 0;
        }
    }
}
