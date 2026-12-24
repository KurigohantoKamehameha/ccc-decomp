extern "C" int Pak_PendingCount();

extern "C" int Field_IsLevelPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
