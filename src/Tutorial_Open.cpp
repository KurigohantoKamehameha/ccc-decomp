#include "game/mem_funcs.h"
#include "game/tutorial_funcs.h"

void Tutorial_Open(int p0)
{
    int result = (int)Mem_New(0x6C);
    if (result == 0) {
        return;
    }
    Tutorial_Ctor((Tutorial *)result, p0);
}
