extern "C" {
#include "game/battle.h"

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
extern int BattleUnit_GetCharaKind(BattleUnit *);
extern int BattleUnit_GetCharaId(BattleUnit *);
extern ServantParams *ServantParam_Ctor(ServantParams *);
extern int ServantParam_Copy(ServantParams *, int, int);
extern int EnemyParam_Copy(EnemyParams *, int, int);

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
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, BattleUnit_GetCharaId(unit), -1)) {
            if (servant.flags & g_FoeFlagMask)
                return 1;
        }
    } else if (type == 2) {
        EnemyParams enemy;
        if (EnemyParam_Copy(&enemy, BattleUnit_GetCharaId(unit), 1)) {
            if (enemy.flags & g_FoeFlagMask)
                return 1;
        }
    }
    return 0;
}
}
