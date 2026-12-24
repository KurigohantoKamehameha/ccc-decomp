#include "game/funcs.h"
struct S1 { char pad0[0x4]; int f4; };
extern "C" S1* Portrait_FindEvent();
extern "C" void Portrait_FreeEvent(void)
{
    S1* result = Portrait_FindEvent();
    if (result == 0) {
        return;
    }
    TexBank_Free(result->f4);
}
