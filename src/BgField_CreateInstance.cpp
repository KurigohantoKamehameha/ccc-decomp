#include "game/bg_field.h"
#include "game/bg_field_funcs.h"
#include "game/mem_funcs.h"
extern "C" struct BgField *g_BgField;

bool BgField_CreateInstance(int arg0, int arg1, int arg2, int arg3)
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
