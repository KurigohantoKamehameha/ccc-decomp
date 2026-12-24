#include "game/funcs.h"
#include "game/protos.h"
extern "C" void TexBank_Destroy(void *);

extern "C" void TexBank_Free(int x)
{
    void *p = TexBank_Get(x);
    if (p)
        TexBank_Destroy(p);
}
