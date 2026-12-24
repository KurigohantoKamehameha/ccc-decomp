extern "C" {
#include "game/battle.h"
int BattleCmd_IsHougu(int);

int Battle_HasHouguCmd(int index, unsigned char includeUsed)
{
    Battle *battle = Battle_Get();
    if (!battle)
        return 0;
    int found = 0;
    int i = 0;
    BattleSide *sides = battle->side;
    int *commands = sides[index].cmd;
    unsigned int usedAddress = (unsigned int)sides[index].used;
    for (; i < 6; ++i, ++commands) {
        if (BattleCmd_IsHougu(*commands) && (includeUsed || !*(unsigned char *)(usedAddress + i))) {
            found = 1;
            break;
        }
    }
    return found;
}
}
