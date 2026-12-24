extern "C" int g_EventUI;
extern "C" int EventUI_StartOpen(int, int, int, int);

extern "C" void EventUI_Open(int p0, int p1)
{
    if (g_EventUI == 0) {
        return;
    }
    EventUI_StartOpen(g_EventUI, p0, p1, p1);
}
