extern "C" void *Event_Get(void);
extern "C" void Event_ClearBusy(void *);

extern "C" void Event_ClearCurrentBusy(void)
{
    void *p = Event_Get();
    if (p)
        Event_ClearBusy(p);
}
