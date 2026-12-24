#include "game/look_at_funcs.h"

extern "C" float D_089A8530;
extern "C" float D_089A8534;
extern "C" float D_08A282D0;
extern "C" float D_08A282D4;

void LookAt_StaticInit(void)
{
    D_08A282D0 = D_089A8530 * 0.125f;
    D_08A282D4 = D_089A8534 / 3.0f;
}
