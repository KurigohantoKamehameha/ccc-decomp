#include "game/character_data.h"

struct Actor;
struct Q {
    char b[5];
};

extern "C" const Actor *Chara_GetSlot(int i)
{
    if (i >= 0 && (unsigned)i < 256)
        return (const Actor *)&g_CharaNames[i];
    return 0;
}
