struct OptionMenu;
struct SaveConfig;
struct S1 {
    char pad0[0x8];
    int bgmVolume;
    int voiceVolume;
};

extern "C" int g_Sound;
extern "C" int Sound_SetBgmLevel(int, int);
extern "C" int Sound_SetVoiceLevel(int, int);

extern "C" void OptionMenu_ApplyVolume(OptionMenu *optionMenu, SaveConfig *saveConfig)
{
    int p0 = (int)optionMenu;
    S1 *p1 = (S1 *)saveConfig;
    Sound_SetBgmLevel(g_Sound, ((p1->bgmVolume & 0xFF) & 0xFF));
    Sound_SetVoiceLevel(g_Sound, ((p1->voiceVolume & 0xFF) & 0xFF));
}
