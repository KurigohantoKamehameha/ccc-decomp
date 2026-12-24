extern "C" int Pak_PendingCount();

extern "C" int Field_IsResidentPakReady(void)
{
    if (!Pak_PendingCount())
        return 1;
    return 0;
}
