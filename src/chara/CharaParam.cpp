#include "game/chara_id_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/master_param_funcs.h"
#include "game/save.h"
#include "game/servant_param_funcs.h"

typedef struct First {
    short id;
    char pad[0x16];
} First;

typedef struct Servant {
    short id;
    char pad[0x6A];
} Servant;

typedef struct Other {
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

int CharaParam_FindIndex(int arg0)
{
    int var_s1;
    int var_s2;
    var_s2 = -(1 & 0xFFFFFFFFFFFFFFFF);
    var_s1 = 0;
loop_1:
    if (!(CharaParam_GetId(var_s1) != arg0)) {
        var_s2 = var_s1;
    } else {
        var_s1 += 1;
        if (var_s1 < 0x100) {
            goto loop_1;
        }
    }

    return var_s2;
}

typedef struct CharaParamView {
    short f0;
    short level;
} CharaParamView;

struct H {
    CharaParamView *p;
    int v;

    H(CharaParamView *s)
    {
        v = -1;
        p = s;
    }
};

void CharaParam_SetLevel(int level, int b, CharaParamView *charaParam)
{
    ServantParam_SetLevel(level, (ServantParam *)b);
    if (charaParam) {
        charaParam->level = level;
        H h(charaParam);

        h.v = CharaParam_FindIndex(charaParam->f0);
        MasterParam_CalcMaxMp((State *)&h, 0);
    }
}
