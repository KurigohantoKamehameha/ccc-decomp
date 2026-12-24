struct Sound;
extern "C" int SoundSystem_Shutdown(int, int, int, int);

extern "C" void Sound_Shutdown(Sound *sound, int b, int c, int d)
{
    SoundSystem_Shutdown((int)sound, b, c, d);
}
