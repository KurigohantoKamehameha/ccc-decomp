#include "game/dead_end_funcs.h"

extern "C" char g_DeadEndGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

void DeadEnd_StaticInit(void)
{
    __record_needed_destruction(g_DeadEndGlobalDtorNode);
}
