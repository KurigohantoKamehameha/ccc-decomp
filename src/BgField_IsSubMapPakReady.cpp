extern "C" int Pak_PendingCount(int);

extern "C" int BgField_IsSubMapPakReady(int a)
{
    if (!Pak_PendingCount(a))
        return 1;
    return 0;
}
