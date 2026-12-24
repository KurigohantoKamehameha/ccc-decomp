#include "game/funcs.h"
extern "C" int g_FieldParamTable;

extern "C" void Field_ReleaseParamList(void)
{
    if (g_FieldParamTable == 0) {
        return;
    }
    File_Free(g_FieldParamTable);
    g_FieldParamTable = 0;
    return;
}
