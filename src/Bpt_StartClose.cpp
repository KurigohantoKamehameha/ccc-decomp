#include "game/bpt.h"

extern "C" void Bpt_StartClose(Bpt *bpt)
{
    bpt->f48 = 2;
}
