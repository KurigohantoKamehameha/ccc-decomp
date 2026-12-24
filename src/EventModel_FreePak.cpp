struct EventModel;
extern "C" int Pak_ReleaseByName(int);
extern "C" int Pak_Release(int);

extern "C" int EventModel_FreePak(EventModel *eventModel)
{
    int p0 = (int)eventModel;
    Pak_ReleaseByName((p0 + 108));
    int r1 = Pak_Release((p0 + 108));
    return r1;
}
