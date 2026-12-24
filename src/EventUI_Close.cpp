extern "C" void *g_EventUI;
extern "C" void EventUI_StartClose(void *);

extern "C" void EventUI_Close(void)
{
    if (g_EventUI)
        EventUI_StartClose(g_EventUI);
}
