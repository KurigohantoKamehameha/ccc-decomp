#include "game/chara_funcs.h"
#include "game/libc_funcs.h"
#include "game/chara_globals.h"
#include "game/character_data.h"

extern "C" {

int Chara_FindIdByName(const char *name)
{
    int i = 0;
    if (i < g_CharaNameCount) {
        char (*current)[5] = g_CharaNames + i;
        do {
            if (strcmp(*current, name) == 0)
                return i;
            ++i;
            ++current;
        } while (i < g_CharaNameCount);
    }
    return -1;
}
}
