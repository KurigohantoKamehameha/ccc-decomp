struct S1 { char pad0[0x8]; int f8; int fC; };
extern "C" int g_Sound;
extern "C" int Sound_SetBgmLevel(int, int);
extern "C" int Sound_SetVoiceLevel(int, int);
extern "C" int OptionMenu_ApplyVolume(int p0, S1 *p1)
{
    Sound_SetBgmLevel(g_Sound, ((p1->f8 & 0xFF) & 0xFF));
    int result = Sound_SetVoiceLevel(g_Sound, ((p1->fC & 0xFF) & 0xFF));
    return result;
}
