#include "game/funcs.h"
#include "game/protos.h"

extern "C" int Backlog_IsShown(void)
{
    return Field_HasFlag(128);
}
