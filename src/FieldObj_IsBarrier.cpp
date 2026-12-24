#include "game/field_obj.h"

extern "C" char D_089BDAD0[];
extern "C" char D_089BDB98[];
extern "C" int strstr(void *, void *);

extern "C" void FieldObj_IsBarrier(FieldObj *p0)
{
    if (!(p0->name[0] == 0)) {
        int r0 = strstr((&D_089BDAD0), ((char *)p0 + 288));
        if (!(r0 != 0)) {
            int r1 = strstr((&D_089BDB98), ((char *)p0 + 288));
            if (!(r1 != 0)) {
                p0->drawFlags = (p0->drawFlags | 0x4);
            }
        }
    }
    return;
}
