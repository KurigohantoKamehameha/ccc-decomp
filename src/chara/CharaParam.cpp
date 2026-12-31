#include "game/ref.h"
#include "game/addr.h"
#include "game/actor_params.h"
#include "game/chara_id_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/enemy_param_globals.h"
#include "game/libc_funcs.h"
#include "game/master_param_funcs.h"
#include "game/param_funcs.h"
#include "game/save.h"
#include "game/servant_param_funcs.h"

int EnemyParam_Copy(EnemyParam *enemyParam, Addr id, int unused)
{
    short size;
    if (id < 0x96) {
        memset(enemyParam, 0, sizeof(EnemyParam));
        return 0;
    }
    size = 0x48;
    memcpy(enemyParam, g_EnemyParamTbl + (id - 0x96) * size, 0x48);
    int baseHp, mp;
    baseHp = enemyParam->baseHp;
    mp = enemyParam->baseMp;
    enemyParam->hp = baseHp;
    enemyParam->maxHp = baseHp;
    enemyParam->mp = mp;
    enemyParam->maxMp = mp;
    return 1;
}

typedef struct First {
    short id;
    char pad[0x16];
} First;

int CharaParam_GetId(int id)
{
    First first;
    ServantParam servant;
    EnemyParam other;
    int result = -1;
    switch (CharaId_Kind(id)) {
    case 0:
        if (MasterParam_Copy((MasterParam *)&first, id))
            result = first.id;
        break;
    case 1:
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, id, g_Save.servantLevel))
            result = servant.id;
        break;
    case 2:
        if (EnemyParam_Copy(&other, id, 1))
            result = other.id;
        break;
    }
    return result;
}

Addr CharaParam_FindIndex(int id)
{
    int found = -1;
    for (int i = 0; i < 0x100; i++) {
        if (CharaParam_GetId(i) == id) {
            found = i;
            break;
        }
    }
    return found;
}

typedef struct CharaParamView {
    short f0;
    short level;
} CharaParamView;

struct H {
    REF(CharaParamView) p;
    int v;

    H(CharaParamView *s)
    {
        v = -1;
        p = s;
    }
};

void CharaParam_SetLevel(int level, Addr servantParam, CharaParamView *charaParam)
{
    ServantParam_SetLevel(level, (ServantParam *)servantParam);
    if (charaParam) {
        charaParam->level = level;
        H state(charaParam);

        state.v = CharaParam_FindIndex(charaParam->f0);
        MasterParam_CalcMaxMp((State *)&state, 0);
    }
}

int Param_AddPercent(int value, int applies, int percent, bool unused)
{
    if (percent != -1 && applies == 1)
        value = (int)((float)(value * (percent + 100)) / 100.0f);
    return value;
}
