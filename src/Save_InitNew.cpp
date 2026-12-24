#include "game/funcs.h"
#include "game/vec.h"

extern "C" {
typedef struct Save { char p[8]; int f8; int fC; char p10[0x24 - 0x10]; int f24; int f28; char p2C[0x88 - 0x2C]; char family[0xC]; char given[0xC]; char nick[0xC]; char pAC[0xEB0 - 0xAC]; char servant[4]; } Save;
typedef struct G2 { int a; unsigned int f; int f8; int fC; } G2;
extern Save g_Save;
extern G2 g_GameState;
extern char g_DefaultFamilyName[1], g_DefaultGivenName[1], D_089A7AF8[1];
extern void Save_Reset(void);
extern void Save_SetPlayer(int);
extern void *CharaParam_FindIndex(void);
extern int sprintf(char *, const char *, ...);

void Save_InitNew(void)
{
    Save_Reset();
    Save_SetPlayer(-1);
    g_Save.f8 = 1;
    g_Save.fC = 0;
    g_Save.f24 = 0x11;
    g_Save.f28 = 0;
    {
        void *p = CharaParam_FindIndex();
        ServantParam_Copy(g_Save.servant, p, -1);
    }
    sprintf(g_Save.family, g_DefaultFamilyName);
    sprintf(g_Save.given, g_DefaultGivenName);
    sprintf(g_Save.nick, D_089A7AF8);
    g_GameState.f = 0;
    g_GameState.f8 = -1;
    g_GameState.fC = -1;
}

}
