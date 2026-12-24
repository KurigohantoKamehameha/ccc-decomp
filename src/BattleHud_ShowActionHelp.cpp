#include "game/battle.h"
#include "game/battle_funcs.h"
#include "game/battle_hud_funcs.h"

template <class T> inline T Clamp(const T &v, const T &lo, const T &hi)
{
    return v < lo ? lo : hi < v ? hi : v;
}

extern "C" {
extern unsigned char g_BattleHelpVisible;
extern int g_BattleHelpMode, g_BattleHelpImage, g_BattleHelpValue, g_BattleHelpSide;
}

inline int Lim(int v)
{
    return Clamp<int>(v, 0, 99999);
}

void BattleHud_ShowActionHelp(BattleHud *self, BattleUnit *unit)
{
    int kind, value;
    g_BattleHelpVisible = 1;
    int *a = &g_BattleHelpMode;
    *a = 8;
    kind = unit->side;
    g_BattleHelpImage = 0;
    if (kind >= 2) {
        g_BattleHelpImage = 0x1F40095;
        value = unit->damageTotal;
    } else {
        int b = Battle_TestFlags(0x84);
        kind = unit->side;
        value = unit->damageTotal;
        if (b)
            g_BattleHelpImage = 0x1F40098;
        else {
            int id = unit->state;
            if (id == 0x1F || id == 0x20)
                g_BattleHelpImage = 0x1F40097;
            else
                switch (id) {
                case 0xC:
                case 0xD:
                case 0xE:
                    g_BattleHelpImage = 0x1F40093;
                    break;
                case 8:
                case 9:
                case 0xA:
                case 0xB:
                    g_BattleHelpImage = 0x1F40099;
                    break;
                case 0xF:
                case 0x10:
                case 0x11:
                    g_BattleHelpImage = 0x1F40094;
                    break;
                case 0x12:
                case 0x13:
                    g_BattleHelpImage = 0x1F40098;
                    break;
                default:
                    g_BattleHelpImage = 0x1F400A5;
                    break;
                }
        }
    }
    g_BattleHelpValue = Lim(value);
    int on = 0;
    if (kind != 0 && kind != 2)
        on = 1;
    g_BattleHelpSide = on;
}
