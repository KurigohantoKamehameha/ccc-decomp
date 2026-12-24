extern "C" int SoundSystem_Shutdown(int, int, int, int);

extern "C" int Sound_Shutdown(int a, int b, int c, int d)
{
    return SoundSystem_Shutdown(a, b, c, d);
}
