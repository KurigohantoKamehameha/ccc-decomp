#include "game/item_param.h"
#include "game/chara_id_funcs.h"
#include "game/equip_funcs.h"
#include "game/master_param_funcs.h"

struct Param {
    short f0, a, b, c, f8, d, e, f, g, result;
};

struct State {
    Param *p;
    int id;
};

void MasterParam_CalcMaxMp(State *s, int arg1)
{
    State unused;
    State *pu = &unused;
    State local = *s;
    Param *p = local.p;
    if (p && !CharaId_Kind(local.id)) {
        p->result = (int)(p->b + (p->a * p->c) / 100.0f);
        if (p->d != -1 && p->e != -1) {
            EquipParam *e = Equip_Find(p->d, p->e);
            if (e)
                p->result += e->maxMp != -1 ? e->maxMp : 0;
        }
        if (p->f != -1 && p->g != -1) {
            EquipParam *e = Equip_Find(p->f, p->g);
            if (e)
                p->result += e->maxMp != -1 ? e->maxMp : 0;
        }
    }
}
