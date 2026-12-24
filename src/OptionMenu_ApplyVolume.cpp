struct S1 {
    char pad0[0x8];
    int bgmVolume;
    int voiceVolume;
};

extern "C" int g_Sound;
extern "C" int Sound_SetBgmLevel(int, int);
extern "C" int Sound_SetVoiceLevel(int, int);

extern "C" int OptionMenu_ApplyVolume(int p0, S1 *p1)
{
    Sound_SetBgmLevel(g_Sound, ((p1->bgmVolume & 0xFF) & 0xFF));
    int result = Sound_SetVoiceLevel(g_Sound, ((p1->voiceVolume & 0xFF) & 0xFF));
    return result;
}
