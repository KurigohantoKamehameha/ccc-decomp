#include "game/funcs.h"
extern "C" int Surface_Dtor(void *, int);

extern "C" void ItemMenuIcon_Dtor(int p0, int p1)
{
    if (!(p0 == 0)) {
        Surface_Dtor(((char *)p0 + 80), 0x2);
        Surface_Dtor((void *)p0, 0x2);
        if (!((p1 & 0x1) == 0)) {
            Mem_Free((void *)(p0));
        }
    }
    return;
}
