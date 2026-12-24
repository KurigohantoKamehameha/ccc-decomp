extern "C" {
int SoundSystem_UnloadModules();
int At3_Shutdown();
int SeVoice_Shutdown();
int sceWaveExit();

int SoundSystem_Shutdown(void)

{
    int iVar1;

    iVar1 = At3_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SeVoice_Shutdown();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = sceWaveExit();
    if (iVar1 < 0) {
        return -1;
    }
    iVar1 = SoundSystem_UnloadModules();
    if (iVar1 < 0) {
        return -1;
    }
    return iVar1;
}
}
