#include "game/funcs.h"

struct S1 {
    char pad0[0x4];
    int bank;
};

extern "C" S1 *Portrait_Find();

extern "C" void Portrait_Free(void *arg0)
{
    S1 *result = Portrait_Find();
    if (result == 0) {
        return;
    }
    TexBank_Free(result->bank);
}
