#include "game/chara_id_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/servant_param_funcs.h"

extern "C" {
typedef struct ServantParam
{
    char pad00[0x42];
    short resourceIndex;
    char pad44[0x28];
} ServantParam;

typedef struct EnemyParam
{
    char pad00[0x44];
    short resourceIndex;
    char pad46[0x12];
} EnemyParam;

int CharaId_GetResourceIndex(int id)
{
    ServantParam servant;
    EnemyParam enemy;
    int result = 0;
    int kind = CharaId_Kind(id);
    switch (kind) {
    case 0:
        break;
    case 1: {
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, id, -1))
            result = servant.resourceIndex;
        break;
    }
    case 2: {
        if (EnemyParam_Copy(&enemy, id, 1))
            result = enemy.resourceIndex;
        break;
    }
    }
    return result;
}
}
