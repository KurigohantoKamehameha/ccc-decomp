extern "C" int sceUtilityLoadModule(int);

extern "C" int Movie_LoadModules(void)
{
    int r0 = sceUtilityLoadModule(0x303);
    if (r0 >= 0) {
        return 0;
    }
    return -1;
}
