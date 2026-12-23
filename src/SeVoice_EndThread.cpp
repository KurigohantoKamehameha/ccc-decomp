extern "C" {
extern int *D_08A29A98;
extern unsigned char D_08A29A9C;
extern void sceKernelWaitThreadEnd(int, void *);
extern void sceKernelDeleteThread(int);
}
extern "C" int SeVoice_EndThread(void) {
    int *p = D_08A29A98; unsigned char *f = &D_08A29A9C; *f = 0; sceKernelWaitThreadEnd(*p, 0); sceKernelDeleteThread(*D_08A29A98);
    return 0;
}
