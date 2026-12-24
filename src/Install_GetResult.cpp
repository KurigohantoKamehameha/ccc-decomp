#include "game/install.h"

extern "C" int Install_GetResult(Install *s)
{
    return s->result;
}
