#include "game/portrait_funcs.h"
#include "game/tex_bank_funcs.h"

struct S1 {
    char pad0[0x4];
    int bank;
};

extern "C" S1 *Portrait_FindEvent();

void Portrait_FreeEvent(int arg0)
{
    S1 *result = Portrait_FindEvent();
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}
