extern "C" {
#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_unit_funcs.h"
#include "game/enemy_param_funcs.h"
#include "game/servant_param_funcs.h"

typedef struct ServantParams
{
    char pad00[0x44];
    short flags;
    char pad46[0x26];
} ServantParams;

typedef struct EnemyParams
{
    char pad00[0x46];
    short flags;
    char pad48[0x10];
} EnemyParams;

extern int g_FoeFlagMask;

bool Battle_IsFoeFlagged(void)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    BattleUnit **units = battle->units;
    BattleUnit *unit = units[1];
    if (!unit)
        return 0;
    int type = BattleUnit_GetCharaKind(unit);
    if (type == 1) {
        ServantParams servant;
        ServantParam_Ctor((ServantParam *)&servant);
        if (ServantParam_Copy((ServantParam *)&servant, BattleUnit_GetCharaId(unit), -1)) {
            if (servant.flags & g_FoeFlagMask)
                return 1;
        }
    } else if (type == 2) {
        EnemyParams enemy;
        if (EnemyParam_Copy((EnemyParam *)&enemy, BattleUnit_GetCharaId(unit), 1)) {
            if (enemy.flags & g_FoeFlagMask)
                return 1;
        }
    }
    return 0;
}
}
