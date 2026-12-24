extern "C" void *g_EventUI;
extern "C" int EventUI_GetReady(void *);

extern "C" int EventUI_IsReady(void)
{
    if (g_EventUI)
        return EventUI_GetReady(g_EventUI);
    return 0;
}
