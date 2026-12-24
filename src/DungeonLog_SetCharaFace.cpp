#include "game/save.h"
#include "game/dungeon_hud.h"
#include "game/mob.h"
#include "game/dungeon_log_funcs.h"
#include "game/mob_funcs.h"
#include "game/var_funcs.h"
#include "game/layout_funcs.h"
#include "game/story_vars.h"

extern "C" {
void DungeonLog_SetCharaFace(DungeonHud *dungeonHud, int a1, int arg2)
{
    int s2 = -1;
    int s1 = 0;
    switch (a1) {
    case 0x24:
        s2 = 0x2BC;
        break;
    case 0x26:
        s2 = 0x2BC;
        break;
    case 0x12:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2BD;
            break;
        case 1:
            s2 = 0x2BE;
            break;
        case 2:
            s2 = 0x2BF;
            break;
        case 3:
            s2 = 0x2C0;
            break;
        case 4:
            s2 = 0x2C1;
            break;
        }
        break;
    case 0x7:
        s2 = 0x2C2;
        break;
    case 0x1E:
        s2 = 0x2C3;
        break;
    case 0x14:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2C4;
            break;
        case 1:
            s2 = 0x2C5;
            break;
        case 2:
            s2 = 0x2C6;
            break;
        case 3:
            s2 = 0x2C7;
            break;
        case 4:
            s2 = 0x2C8;
            break;
        }
        break;
    case 0x9:
        s2 = 0x2C9;
        break;
    case 0x27:
        s2 = 0x2CA;
        break;
    case 0xB:
        s2 = 0x2CB;
        break;
    case 0x6:
        s2 = 0x2CC;
        break;
    case 0x23:
        s2 = 0x2CD;
        break;
    case 0x11:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2CE;
            break;
        case 1:
            s2 = 0x2CF;
            break;
        case 2:
            s2 = 0x2D0;
            break;
        case 3:
            s2 = 0x2D1;
            break;
        case 4:
            s2 = 0x2D2;
            break;
        }
        break;
    case 0x22:
        s2 = 0x2D3;
        break;
    case 0x3:
        s2 = 0x2D4;
        break;
    case 0x2:
        s2 = 0x2D5;
        if (Var_Get(VAR_RIN_COSTUME) == 1) {
            s1 = 1;
        }
        break;
    case 0x18:
        s2 = 0x2D6;
        break;
    case 0x98:
        s2 = 0x2D7;
        {
            int v = Var_Get(VAR_SAKURA_COSTUME);
            if (v == 1) {
                s1 = 1;
            } else if (v == 2 || v == 3) {
                s1 = 2;
            }
        }
        break;
    case 0x19:
        s2 = 0x2D8;
        break;
    case 0x4:
        s2 = 0x2D9;
        break;
    case 0x13:
        switch (g_Save.chosenServantCostume) {
        case 0:
            s2 = 0x2DA;
            break;
        case 1:
            s2 = 0x2DB;
            break;
        case 2:
            s2 = 0x2DC;
            break;
        case 3:
            s2 = 0x2DD;
            break;
        case 4:
            s2 = 0x2DE;
            break;
        }
        break;
    case 0xF:
        s2 = 0x2DF;
        break;
    }
    if (s2 != -1) {
        int packed = (s2 << 16) | s1;
        Mob_SetPartFrame(((struct Mob *)dungeonHud->logMob)->layout, 1, packed >> 16);
        Mob_SetPartFrame(((struct Mob *)dungeonHud->logMob)->layout, 2, packed >> 16);
        Mob_SetPartImage(((struct Mob *)dungeonHud->logMob)->layout, 1, 0, packed);
        Mob_SetPartImage(((struct Mob *)dungeonHud->logMob)->layout, 2, 0, packed);
    }
}
}
