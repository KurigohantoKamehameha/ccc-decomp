extern "C" void *Event_Get(int);
extern "C" void Event_RefreshPaks(void *, int);

extern "C" void Event_RefreshCurrentPaks(int a)
{
    void *p = Event_Get(a);
    if (p)
        Event_RefreshPaks(p, a);
}
