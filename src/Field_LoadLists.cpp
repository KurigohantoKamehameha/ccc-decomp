#include "game/field_funcs.h"
#include "game/file_funcs.h"

extern "C" char D_08A1FC50[];
extern "C" int g_FieldDirList;
extern "C" char D_08A1FC6C[];
extern "C" int g_FieldFileList;

int Field_LoadLists(void)
{
    int r0 = (int)File_Load((const char *)(&D_08A1FC50), 0, 0, -1, 0, 0);
    g_FieldDirList = r0;
    int r1 = (int)File_Load((const char *)(&D_08A1FC6C), 0, 0, -1, 0, 0);
    g_FieldFileList = r1;
    return 0x1;
}
