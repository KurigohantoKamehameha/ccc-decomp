#include "game/field_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/mem_funcs.h"
#include "game/field_scene_globals.h"

struct T;

bool FieldScene_Create(unsigned char a)
{
    if (!g_FieldScene) {
        struct T *r = 0;
        struct T *p = (struct T *)Mem_New(0x210);
        if (p) {
            FieldScene_Ctor((FieldScene *)p, a);
            r = p;
        }
        g_FieldScene = (FieldScene *)r;
        FieldScene_Init((FieldScene *)g_FieldScene);
        Field_SetSkipNext(a);
    }
    return g_FieldScene != 0;
}
