extern unsigned char D_08A2B65B;
extern void *g_Sound;
void func_08912F08(void *);
int func_08912D28(void *, int);
int sceKernelDelayThread(int);
void func_0890DA00(void);
int criFs_FinalizeLibrary(void);
int sceKernelExitGame(void);
int func_0896C194(void)
{
    if (D_08A2B65B) {
        if (g_Sound) func_08912F08(g_Sound);
        if (func_08912D28(g_Sound, 0) || func_08912D28(g_Sound, 1)) {
            while (func_08912D28(g_Sound, 0) || func_08912D28(g_Sound, 1)) sceKernelDelayThread(10000);
        }
        func_0890DA00();
        criFs_FinalizeLibrary();
    }
    sceKernelExitGame();
    return 0;
}
