#include "game/field_funcs.h"
#include "game/file_funcs.h"

extern "C" char D_08A20200[];
extern "C" int g_FieldParamTable;

int Field_LoadParamList(void)
{
    int r0 = (int)File_Load((const char *)(&D_08A20200), 0, 0, -1, 0, 0);
    g_FieldParamTable = r0;
    return 0x1;
}
