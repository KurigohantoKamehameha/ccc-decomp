#include "game/flag_funcs.h"
#include "game/inventory_funcs.h"
#include "game/libc_funcs.h"
#include "game/save.h"
#include "game/save_funcs.h"
#include "game/var_funcs.h"

extern "C" {
extern int g_Flags[256], g_Vars[256];
extern const int g_NewGamePlusFlags[258];

void Save_StartNewGamePlus(void)
{
    char enemyKills[0x1B8];
    InvSlot items[0x180];
    SaveConfig config;
    int flags[256];
    int vars[256];
    char names[3][12];
    int pairs[2];
    int flagIds[258];
    int varIds[4];
    int i;
    memset(flags, 0, 0x400);
    memset(vars, 0, 0x400);
    long long stamp = g_Save.playTime;
    int money = g_Save.money;
    int clearCount = g_Save.clearCount;
    memcpy(&config, &g_Save.config, 0x1C);
    memcpy(enemyKills, g_Save.enemyKills, 0x1B8);
    memcpy(items, g_Save.inv, 0xC00);
    memcpy(flagIds, g_NewGamePlusFlags, 0x408);
    for (i = 0; i < 258; i++) {
        if (Flag_Get(flagIds[i])) {
            int flagId = flagIds[i];
            int wordIndex = flagId / 32;
            int bit = flagId % 32;
            flags[wordIndex] |= 1 << bit;
        }
    }
    varIds[0] = 0x5B;
    varIds[1] = 0x5C;
    varIds[2] = 0x5D;
    varIds[3] = 0x5E;
    for (i = 0; i < 4; i++)
        vars[varIds[i]] = Var_Get(varIds[i]);
    strcpy(names[0], g_Save.familyName);
    strcpy(names[1], g_Save.givenName);
    strcpy(names[2], g_Save.nickName);
    int playerProfile = g_Save.playerProfile;
    memset(&g_Save, 0, 0x67410);
    g_Save.money = money;
    g_Save.clearCount = clearCount;
    g_Save.playTime = stamp;
    memcpy(&g_Save.config, &config, 0x1C);
    memcpy(g_Save.enemyKills, enemyKills, 0x1B8);
    memcpy(g_Flags, flags, 0x400);
    memcpy(g_Vars, vars, 0x400);
    strcpy(g_Save.familyName, names[0]);
    strcpy(g_Save.givenName, names[1]);
    strcpy(g_Save.nickName, names[2]);
    g_Save.playerProfile = playerProfile;
    Inventory_CarryOver(g_Save.inv, items);
    pairs[0] = 0x650002;
    pairs[1] = 0x660000;
    for (i = 0; i < 2; i++)
        Inventory_SetCount(pairs[i] >> 16, pairs[i] & 0xFFFF, 0);
    Save_SetPlayer(-1);
    g_Save.playerId = -1;
    g_Save.servantId = -1;
    g_Save.chapter = 3;
}
}
