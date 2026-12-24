#include "game/advice_funcs.h"

extern "C" char g_AdviceGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

void Advice_StaticInit(void)
{
    __record_needed_destruction(g_AdviceGlobalDtorNode);
}
