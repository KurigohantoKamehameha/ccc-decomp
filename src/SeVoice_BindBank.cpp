extern "C" int sceSsBindSoundData(int, int, int, int);

extern "C" int SeVoice_BindBank(int a, int b, int c, int d)
{
    return sceSsBindSoundData(a, b, c, d);
}
