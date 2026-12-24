#include "game/field_directory.h"
#include "game/save.h"
#include "game/field_directory_funcs.h"
#include "game/field_funcs.h"
#include "game/libc_funcs.h"
#include "game/var_funcs.h"
#include "game/story_vars.h"

extern "C" {
extern char D_08A1FFF8[1], D_08A2001C[1], D_08A20040[1], D_08A20064[1], D_08A20088[1], D_08A200AC[1];

void Field_MakeSubMapPakName(FieldMapPack *fieldMapPack, int path, char *out, int a, int sel)
{
    FieldDirectory d;
    int area;
    int v;
    FieldDirectory_Ctor(&d);
    FieldDirectory_Find(path, &d);
    area = g_Save.chosenServantId;
    v = sel;
    if (sel < 0)
        v = g_Save.chosenServantCostume;
    if (d.hasServantVariant) {
        if (area == 0x11)
            sprintf(out, D_08A1FFF8, path, v);
        else if (area == 0x12)
            sprintf(out, D_08A2001C, path, v);
        else if (area == 0x13)
            sprintf(out, D_08A20040, path, v);
        else
            sprintf(out, D_08A20064, path, v);
    } else if (d.hasVarVariant) {
        sprintf(out, D_08A20088, path, Var_Get(VAR_SAKURA_COSTUME));
    } else {
        sprintf(out, D_08A200AC, path);
    }
    FieldDirectory_Dtor(&d, 2);
}
}
