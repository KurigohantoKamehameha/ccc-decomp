extern "C" int SoundSystem_LoadModules(void);
extern "C" int sceWaveInit(void);
extern "C" int SeVoice_Init(void);
extern "C" int At3_Init(void);

extern "C" int SoundSystem_Init(void)
{
    if (SoundSystem_LoadModules() < 0)
        return -1;
    if (sceWaveInit() < 0)
        return -1;
    if (SeVoice_Init() < 0)
        return -1;
    int r = At3_Init();
    if (r < 0)
        return -1;
    return r;
}
