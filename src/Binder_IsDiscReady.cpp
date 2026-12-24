extern "C" int sceUmdGetDriveStat(void);

extern "C" int Binder_IsDiscReady(void)
{
    int st = sceUmdGetDriveStat();
    if ((st & 0x20) && !(st & 5))
        return 1;
    return 0;
}
