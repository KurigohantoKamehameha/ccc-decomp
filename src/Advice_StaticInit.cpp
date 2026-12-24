#include "game/advice_funcs.h"

extern "C" char g_AdviceGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

int Advice_StaticInit(void)
{
    return __record_needed_destruction(g_AdviceGlobalDtorNode);
}
