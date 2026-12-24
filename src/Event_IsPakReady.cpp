struct Event;
extern "C" int Pak_PendingCount(int, int, int, int);

extern "C" int Event_IsPakReady(Event *event, int b, int c, int d)
{
    if (!Pak_PendingCount((int)event, b, c, d))
        return 1;
    return 0;
}
