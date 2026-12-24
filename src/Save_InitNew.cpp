#include "game/funcs.h"
#include "game/vec.h"
#include "game/save.h"

extern "C" {
extern char g_DefaultFamilyName[1], g_DefaultGivenName[1], D_089A7AF8[1];
extern void Save_Reset(void);
extern void Save_SetPlayer(int);
extern void *CharaParam_FindIndex(void);
extern int sprintf(char *, const char *, ...);

void Save_InitNew(void)
{
    Save_Reset();
    Save_SetPlayer(-1);
    g_Save.playerId = 1;
    g_Save.playerOutfit = 0;
    g_Save.servantId = 0x11;
    g_Save.servantCostume = 0;
    {
        void *p = CharaParam_FindIndex();
        ServantParam_Copy(((char *)&g_Save.servantParam), p, -1);
    }
    sprintf(g_Save.familyName, g_DefaultFamilyName);
    sprintf(g_Save.givenName, g_DefaultGivenName);
    sprintf(g_Save.nickName, D_089A7AF8);
    g_GameState.flags = 0;
    g_GameState.nextArea = -1;
    g_GameState.fC = -1;
}

}
