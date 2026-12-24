#include "game/funcs.h"
#include "game/bg_field.h"
extern "C" struct BgField *g_BgField;
extern "C" void BgField_Ctor(struct BgField *);

extern "C" bool BgField_CreateInstance(int arg0, int arg1, int arg2, int arg3)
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
