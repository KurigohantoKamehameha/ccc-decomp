#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/mem_funcs.h"
#include "game/bg_field_globals.h"

bool BgField_CreateInstance(void)
{
    if (!g_BgField) {
        struct BgField *r = 0;
        struct BgField *p = (struct BgField *)Mem_New(0x200);
        if (p) {
            BgField_Ctor(p);
            r = p;
        }
        g_BgField = r;
    }
    return g_BgField != 0;
}
