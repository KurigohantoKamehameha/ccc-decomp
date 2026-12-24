#include "game/save.h"
#include "game/chara_id_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/master_param_funcs.h"
#include "game/servant_param_funcs.h"

extern "C" {
typedef struct First
{
    short id;
    char pad[0x16];
} First;

typedef struct Servant
{
    short id;
    char pad[0x6A];
} Servant;

typedef struct Other
{
    short id;
    char pad[0x56];
} Other;

int CharaParam_GetId(int id)
{
    First first;
    Servant servant;
    Other other;
    int result = -1;
    switch (CharaId_Kind(id)) {
    case 0:
        if (MasterParam_Copy(&first, id))
            result = first.id;
        break;
    case 1:
        ServantParam_Ctor((ServantParam *)&servant);
        if (ServantParam_Copy((ServantParam *)&servant, id, g_Save.servantLevel))
            result = servant.id;
        break;
    case 2:
        if (EnemyParam_Copy((EnemyParam *)&other, id, 1))
            result = other.id;
        break;
    }
    return result;
}
}
