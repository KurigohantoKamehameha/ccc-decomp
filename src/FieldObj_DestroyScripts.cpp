#include "game/field_obj_funcs.h"

extern "C" char g_FieldObjScripts[];
extern "C" char Script_Dtor[];
extern "C" int __vec_delete(void *, int, int, void *, int, int);

int FieldObj_DestroyScripts(void)
{
    int r0 = __vec_delete((&g_FieldObjScripts), 0x20, 0xE0, (&Script_Dtor), 0, 0);
    return r0;
}
