#include "game/field_funcs.h"
#include "game/file_funcs.h"
#include "game/field_globals.h"

extern "C" char D_08A1FC50[];
extern "C" char D_08A1FC6C[];

int Field_LoadLists(void)
{
    int r0 = (int)File_Load((const char *)(&D_08A1FC50), 0, 0, -1, 0, 0);
    g_FieldDirList = r0;
    int r1 = (int)File_Load((const char *)(&D_08A1FC6C), 0, 0, -1, 0, 0);
    g_FieldFileList = (FieldFileList *)r1;
    return 0x1;
}
