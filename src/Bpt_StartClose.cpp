#include "game/bpt.h"

extern "C" void Bpt_StartClose(Bpt *bpt)
{
    bpt->state = 2;
}
