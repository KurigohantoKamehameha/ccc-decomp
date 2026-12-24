#include "game/funcs.h"
#include "game/protos.h"

extern "C" int Backlog_IsShown(int arg0)
{
    return Field_HasFlag(128);
}
