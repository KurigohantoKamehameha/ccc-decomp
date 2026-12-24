#include "game/funcs.h"
extern "C" int g_FieldFileList;
extern "C" int g_FieldDirList;

extern "C" void Field_ReleaseLists(void)
{
    if (!(g_FieldFileList == 0)) {
        File_Free(g_FieldFileList);
        g_FieldFileList = 0;
    }
    if (!(g_FieldDirList == 0)) {
        File_Free(g_FieldDirList);
        g_FieldDirList = 0;
    }
    return;
}
