#include "game/chara_id_funcs.h"

extern "C" {
static inline int IsChara(int id)
{
    return id >= 0 && id < 0x28;
}

static inline int IsServant(int id)
{
    return id >= 0x28 && id < 0x96;
}

static inline int IsEnemy(int id)
{
    return id >= 0x96 && id < 0x100;
}

int CharaId_Kind(int id)
{
    if (id < 0 || id >= 0x100)
        return -1;
    if (IsChara(id))
        return 0;
    if (IsServant(id))
        return 1;
    if (IsEnemy(id))
        return 2;
    return -1;
}
}
