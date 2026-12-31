#include "game/ref.h"
#include "game/addr.h"
#include "game/libc_funcs.h"
#include "game/actor_params.h"
#include "game/chara_id_funcs.h"
#include "game/equip_funcs.h"
#include "game/item_param.h"
#include "game/master_param_funcs.h"
#include "game/master_param_globals.h"

extern "C" {
}

int MasterParam_Copy(MasterParam *param, Addr index)
{
    memcpy(param, (g_MasterParamTbl + index * 0x12), 0x12);
    param->maxMp = param->mp = param->baseMp;
    return 1;
}

struct Param {
    short f0, a, b, c, f8, d, e, f, g, result;
};

struct State {
    REF(Param) p;
    int id;
};

void MasterParam_CalcMaxMp(State *state, int unusedMode)
{
    State unused;
    State *unusedPtr = &unused;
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
