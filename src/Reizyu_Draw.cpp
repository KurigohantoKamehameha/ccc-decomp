#include "game/funcs.h"
#include "game/protos.h"
#include "game/reizyu.h"

extern "C" void Reizyu_Draw(Reizyu *reizyu)
{
    Layout_Draw(((char *)&reizyu->layout));
}
