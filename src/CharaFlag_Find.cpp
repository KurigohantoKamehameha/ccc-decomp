#include "game/chara_flag_funcs.h"
#include "game/chara_flag.h"
#include "game/chara_flag_globals.h"

extern "C" {
typedef struct Ent {
    int id;
    int v;
} Ent;

void *CharaFlag_Find(int id)
{
    int i;
    if (g_CharaFlagTbl) {
        for (i = 0; i < (*(int *)&g_CharaFlagCount); i++) {
            if (g_CharaFlagTbl[i].id == id)
                return &g_CharaFlagTbl[i];
        }
    }
    return 0;
}
}
