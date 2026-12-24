extern "C" {
#include "game/battle.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/pad.h"

typedef struct G64 {
    char p[0x54];
    int pressed9;
    char p58[4];
    int pressed10;
} G64;

inline bool IsZero(int v)
{
    return v == 0;
}

int BattleHud_UpdateResultEnd(BattleHud *hud)
{
    if (hud->resultState == 4) {
        G64 *g = ((G64 *)&g_Pad);
        if (IsZero(g->pressed9) || IsZero(g->pressed10)) {
            int on = 1;
            Sound_PlaySeIndex((Sound *)g_Sound, 4, on, 0, 0x7F, 0x40);
            return 1;
        }
    } else if (hud->resultState == 5 && hud->resultPage != 1) {
        Battle *b = Battle_Get();
        if (b)
            b->flags |= 0x8000;
        hud->resultPage = 1;
    }
    return 0;
}
}
