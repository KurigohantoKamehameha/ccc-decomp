#include "game/chara_flag_funcs.h"

extern "C" {
typedef struct Ent {
    int id;
    int v;
} Ent;

extern Ent *g_CharaFlagTbl;
extern int g_CharaFlagCount;

void *CharaFlag_Find(int id)
{
    int i;
    if (g_CharaFlagTbl) {
        for (i = 0; i < g_CharaFlagCount; i++) {
            if (g_CharaFlagTbl[i].id == id)
                return &g_CharaFlagTbl[i];
        }
    }
    return 0;
}
}
