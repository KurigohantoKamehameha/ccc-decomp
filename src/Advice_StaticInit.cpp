extern "C" char g_AdviceGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

extern "C" int Advice_StaticInit(void)
{
    return __record_needed_destruction(g_AdviceGlobalDtorNode);
}
