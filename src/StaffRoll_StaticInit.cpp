extern "C" int g_StaffRollEffectPack;
extern "C" char g_StaffRollGlobalDtorNode[];
extern "C" int __record_needed_destruction(void *);

extern "C" int StaffRoll_StaticInit(void)
{
    g_StaffRollEffectPack = 0;
    int result = __record_needed_destruction((&g_StaffRollGlobalDtorNode));
    return result;
}
