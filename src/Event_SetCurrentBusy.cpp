extern "C" void *Event_Get(void);
extern "C" void Event_SetBusy(void *);

extern "C" void Event_SetCurrentBusy(void)
{
    void *p = Event_Get();
    if (p)
        Event_SetBusy(p);
}
