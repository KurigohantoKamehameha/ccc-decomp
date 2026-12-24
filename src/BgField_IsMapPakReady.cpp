extern "C" int Pak_PendingCount(int);

extern "C" int BgField_IsMapPakReady(int a)
{
    if (!Pak_PendingCount(a))
        return 1;
    return 0;
}
