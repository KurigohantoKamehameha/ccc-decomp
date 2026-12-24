extern "C" int Pak_PendingCount();

extern "C" int Pak_IsIdle(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
