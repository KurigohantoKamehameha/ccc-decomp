extern "C" {
#include "game/battle.h"
int func_0884B8E0(int);

int func_0884BB68(int index, unsigned char includeUsed)
{
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    int found = 0;
    int i = 0;
    BattleSide *sides = battle->side;
    int *commands = sides[index].cmd;
    unsigned int usedAddress = (unsigned int)sides[index].used;
    for (; i < 6; ++i, ++commands) {
        if (func_0884B8E0(*commands) && (includeUsed || !*(unsigned char *)(usedAddress + i))) {
            found = 1;
            break;
        }
    }
    return found;
}
}
