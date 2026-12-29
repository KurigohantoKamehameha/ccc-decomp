#include "game/character_data.h"
#include "game/chara_table_funcs.h"
#include "game/file_funcs.h"
#include "game/chara_globals.h"

extern "C" {
extern char s_cmn_chr_tbl_dat[1];
int memset(...);
int strcpy(...);

void CharaTable_Load(void)
{
    g_CharaNameCount = 0;
    memset(g_CharaNames, 0, sizeof(g_CharaNames));
    int *file = (int *)File_Load(s_cmn_chr_tbl_dat, 0, 0, -1, 0, 0);
    if (file) {
        for (int *offset = file; *offset != 0; offset++) {
            strcpy(g_CharaNames[g_CharaNameCount], (char *)file + *offset);
            g_CharaNameCount++;
        }
        File_Free(file);
    }
}
}
