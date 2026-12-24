extern "C" void* g_EventUI;
extern "C" int EventUI_GetShown(void*);
extern "C" int EventUI_IsShown(void)
{
    if (g_EventUI) return EventUI_GetShown(g_EventUI);
    return 0;
}
