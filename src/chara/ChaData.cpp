#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/cha_data_funcs.h"
#include "game/cha_data_globals.h"
#include "game/chara_globals.h"
#include "game/chara_table_funcs.h"
#include "game/character_data.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"

extern "C" {
extern char s_cmn_chr_tbl_dat[UNSIZED];
}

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

char *ChaData_Text0(Addr index)
{
    if (index < 0 || index >= 0x212)
        return 0;
    char *text = g_ChaDataText;
    Addr count = index * 5;
    for (; count != 0; count--) {
        while (*text++) {
        }
    }
    return text;
}

char *ChaData_Text1(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    REF(char) *chaDataText = &g_ChaDataText;
    int n = i * 5 + 1;
    char *p = *chaDataText;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

char *ChaData_Text2(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    REF(char) *chaDataText = &g_ChaDataText;
    int n = i * 5 + 2;
    char *p = *chaDataText;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

char *ChaData_Text3(int i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    REF(char) *chaDataText = &g_ChaDataText;
    int n = i * 5 + 3;
    char *p = *chaDataText;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}

char *ChaData_Text4(Addr i)
{
    if (i < 0 || i >= 0x212)
        return 0;
    REF(char) *chaDataText = &g_ChaDataText;
    Addr n = i * 5 + 4;
    char *p = *chaDataText;
    for (; n != 0; n--)
        while (*p++)
            ;
    return p;
}
