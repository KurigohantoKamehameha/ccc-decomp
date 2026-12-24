struct EventModel;
extern "C" int Pak_PendingCount(int, int, int, int);

extern "C" int EventModel_IsPakReady(EventModel *eventModel, int b, int c, int d)
{
    if (!Pak_PendingCount((int)eventModel, b, c, d))
        return 1;
    return 0;
}
