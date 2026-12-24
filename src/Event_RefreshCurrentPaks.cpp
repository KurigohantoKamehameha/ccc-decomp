extern "C" void *Event_Get(int, int, int, int);
extern "C" void Event_RefreshPaks(void *, int);

extern "C" void Event_RefreshCurrentPaks(int a, int b, int c, int d)
{
    void *p = Event_Get(a, b, c, d);
    if (p)
        Event_RefreshPaks(p, a);
}
