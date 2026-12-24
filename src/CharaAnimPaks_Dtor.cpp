#include "game/funcs.h"
struct CharaAnimPaks;
extern "C" int CharaAnimPaks_Release(int);

extern "C" void CharaAnimPaks_Dtor(CharaAnimPaks *charaAnimPaks, int p1)
{
    if (charaAnimPaks == 0) {
        return;
    }
    CharaAnimPaks_Release((int)charaAnimPaks);
    if ((p1 & 1) == 0) {
        return;
    }
    Mem_Free((void *)(charaAnimPaks));
}
