#include "game/chara_table_funcs.h"
#include "game/file_funcs.h"
#include "game/chara_globals.h"

extern "C" {
extern char s_cmn_chr_tbl_dat[1];
int memset(...);
int strcpy(...);

void CharaTable_Load(void)
{
    int iVar2;
    int *piVar1;
    int *piVar3;

    g_CharaNameCount = 0;
    memset(0x8b64458, 0, 0x500);
    piVar1 = (int *)File_Load(s_cmn_chr_tbl_dat, 0, 0, 0xffffffff, 0, 0);
    if (piVar1 != (int *)0x0) {
        piVar3 = piVar1;
        iVar2 = *piVar1;
        while (iVar2 != 0) {
            strcpy((char *)(g_CharaNameCount * 5 + 0x8b64458), (char *)((int)piVar1 + iVar2));
            piVar3 = piVar3 + 1;
            g_CharaNameCount = g_CharaNameCount + 1;
            iVar2 = *piVar3;
        }
        File_Free(piVar1);
    }
    return;
}
}
