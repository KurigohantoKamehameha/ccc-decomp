#include "game/field_funcs.h"
#include "game/file_funcs.h"

extern "C" int g_FieldFileList;
extern "C" int g_FieldDirList;

void Field_ReleaseLists(void)
{
    if (!(g_FieldFileList == 0)) {
        File_Free((void *)g_FieldFileList);
        g_FieldFileList = 0;
    }
    if (!(g_FieldDirList == 0)) {
        File_Free((void *)g_FieldDirList);
        g_FieldDirList = 0;
    }
    return;
}
