#include "game/battle_param.h"
#include "game/field_funcs.h"

extern "C" {
BattleParam Field_GetBattleParam(BattleParam *battleParam)
{
    BattleParam s;
    int p = Field_Get();
    int k;
    if (p == 0) {
        s.outcome = 0;
        s.actionCount = 0;
        s.perfectFlags = 0;
        s.battleId = -1;
        s.flags = 0;
        for (k = 0; k < 4; k++) {
            s.slotIds[k] = -1;
            s.paramIds[k] = -1;
            s.unitParams[k] = 0;
            s.f38[k] = -1;
            s.modelVariants[k] = 1;
            s.costumes[k] = -1;
            s.paramOffsets[k] = 0;
        }
        s.battleArea = 0x82;
        s.turnLimit = 0;
        return s;
    }
    return *(BattleParam *)(p + 0x160);
}
}
