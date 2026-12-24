#include "game/dead_end_funcs.h"

extern "C" char g_DeadEndGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

int DeadEnd_StaticInit(void)
{
    return __record_needed_destruction(g_DeadEndGlobalDtorNode);
}
