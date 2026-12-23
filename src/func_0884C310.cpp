extern "C" {
#include "game/battle.h"

typedef struct {
    char pad00[0x44];
    short flags;
    char pad46[0x26];
} ServantParams;

typedef struct {
    char pad00[0x46];
    short flags;
    char pad48[0x10];
} EnemyParams;

extern int D_089AFFD8;
extern int func_0886D04C(BattleUnit *);
extern int func_0886D084(BattleUnit *);
extern ServantParams *ServantParam_Ctor(ServantParams *);
extern int ServantParam_Copy(ServantParams *, int, int);
extern int EnemyParam_Copy(EnemyParams *, int, int);

bool func_0884C310(void)
{
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    BattleUnit **units = battle->units;
    BattleUnit *unit = units[1];
    if (!unit) return 0;
    int type = func_0886D04C(unit);
    if (type == 1) {
        ServantParams servant;
        ServantParam_Ctor(&servant);
        if (ServantParam_Copy(&servant, func_0886D084(unit), -1)) {
            if (servant.flags & D_089AFFD8) return 1;
        }
    } else if (type == 2) {
        EnemyParams enemy;
        if (EnemyParam_Copy(&enemy, func_0886D084(unit), 1)) {
            if (enemy.flags & D_089AFFD8) return 1;
        }
    }
    return 0;
}
}
