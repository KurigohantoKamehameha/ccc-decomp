extern "C" char g_DeadEndGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

extern "C" int DeadEnd_StaticInit(void)
{
    return __record_needed_destruction(g_DeadEndGlobalDtorNode);
}
