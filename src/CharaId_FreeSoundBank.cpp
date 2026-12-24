extern "C" int g_Sound;
extern "C" int CharaId_GetSoundBank();
extern "C" int Sound_FreeBank(int, int, int);

extern "C" int CharaId_FreeSoundBank(int arg0)
{
    int ret = 0;
    int r0 = CharaId_GetSoundBank();
    if (r0 != -1) {
        Sound_FreeBank(g_Sound, r0, g_Sound);
        ret = 1;
    }
    return ret;
}
