extern "C" int sceUtilityLoadModule(int);

extern "C" int SoundSystem_LoadModules(void)
{
    int r = sceUtilityLoadModule(0x300);
    if (r < 0)
        return r;
    r = sceUtilityLoadModule(0x301);
    if (r < 0)
        return r;
    return sceUtilityLoadModule(0x302);
}
