extern "C" {
#include "game/battle.h"
#include "game/layout_funcs.h"
#include "game/battle_hud.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"
#include "game/servant_skill_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"

void BattleHud_EndLevelUp(BattleHud *hud)
{
    int changed;
    int v;
    Layout *l;
    hud->resultState = 3;
    {
        int on = 1;
        Sound_PlaySeIndex((Sound *)g_Sound, 0x20, on, 0, 0x7F, 0x40);
    }
    changed = 0;
    v = ServantSkill_Count(0, 0);
    l = &hud->resultLayout;
    if (v != hud->skillCount) {
        Battle *b;
        hud->skillCount = v;
        changed = 1;
        b = Battle_Get();
        if (b) {
            b->flags |= 0x200000;
            hud->resultTimer = 0;
            hud->supportFlags |= 4;
        }
    }
    if (hud->levelUps <= 0)
        Layout_PlayMotion(l, 0xB, 1, 0);
    else if (changed)
        Layout_PlayMotion(l, 0xC, 1, 0);
    else
        Layout_PlayMotion(l, 0xD, 1, 0);
    hud->levelUps++;
}
}
