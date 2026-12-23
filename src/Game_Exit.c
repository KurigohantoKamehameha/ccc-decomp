extern unsigned char D_08A2B65B;
extern void *g_Sound;
void Sound_SilenceStreams(void *);
int Sound_IsStreamPlaying(void *, int);
int sceKernelDelayThread(int);
void FileTask_CloseLoader(void);
int criFs_FinalizeLibrary(void);
int sceKernelExitGame(void);
int Game_Exit(void)
{
    if (D_08A2B65B) {
        if (g_Sound) Sound_SilenceStreams(g_Sound);
        if (Sound_IsStreamPlaying(g_Sound, 0) || Sound_IsStreamPlaying(g_Sound, 1)) {
            while (Sound_IsStreamPlaying(g_Sound, 0) || Sound_IsStreamPlaying(g_Sound, 1)) sceKernelDelayThread(10000);
        }
        FileTask_CloseLoader();
        criFs_FinalizeLibrary();
    }
    sceKernelExitGame();
    return 0;
}
