#include "game/gfx_cmd_funcs.h"

struct CB {
    int a, b;
    void (*fn)(void);
};

int GfxCmd_RunCallback(void *cArg)
{
    CB *c = (CB *)cArg;
    c->fn();
    return 1;
}
