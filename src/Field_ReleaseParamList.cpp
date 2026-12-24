#include "game/field_funcs.h"
#include "game/file_funcs.h"

extern "C" int g_FieldParamTable;

void Field_ReleaseParamList(void)
{
    if (g_FieldParamTable == 0) {
        return;
    }
    File_Free((void *)g_FieldParamTable);
    g_FieldParamTable = 0;
    return;
}
