#include "game/funcs.h"

extern "C" int Field_IsActive(void)
{
    int r0 = Field_Get();
    return (r0 != 0);
}
