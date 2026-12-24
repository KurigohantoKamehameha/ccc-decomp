extern "C" void *g_EventUI;
extern "C" int EventUI_GetFinished(void *);

extern "C" int EventUI_IsFinished(void)
{
    if (g_EventUI)
        return EventUI_GetFinished(g_EventUI);
    return 0;
}
