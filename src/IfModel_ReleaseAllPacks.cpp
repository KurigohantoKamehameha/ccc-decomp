#include "game/if_model_funcs.h"
#include "game/libc_funcs.h"
#include "game/pak_funcs.h"
#include "game/if_model_globals.h"

extern "C" {
extern char s_pack_s_pak[1];

void IfModel_ReleaseAllPacks(void)
{
    unsigned char **ppuVar1;
    int iVar2;
    char *new_var;
    unsigned char auStack_110[256];
    iVar2 = 0;
    new_var = s_pack_s_pak;
    ppuVar1 = (unsigned char **)&g_IfModelNames;
    do {
        sprintf((char *)auStack_110, new_var, *ppuVar1);
        Pak_ReleaseByName((int)auStack_110);
        Pak_Release((int)auStack_110);
        iVar2 = iVar2 + 1;
        ppuVar1 = ppuVar1 + 1;
    } while (iVar2 < 5);
    return;
}
}
