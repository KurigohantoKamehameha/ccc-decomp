#include "game/funcs.h"
typedef struct S {
    int battleId, flags;
    int slotIds[4], paramIds[4], paramOffsets[4], f38[4], modelVariants[4], costumes[4];
    int battleArea, turnLimit;
    int outcome[3];
    int unitParams[4];
} S;
S Field_GetBattleParam(void)
{
    S s;
    int p = Field_Get();
    int k;
    if (p == 0) {
        s.outcome[0] = 0;
        s.outcome[1] = 0;
        s.outcome[2] = 0;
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
    return *(S *)(p + 0x160);
}
