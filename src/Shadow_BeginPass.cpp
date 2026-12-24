#ifdef __cplusplus
extern "C" {
#endif
int sceGuDisable(int);
int sceGuGetAllStatus();
int sceGuClearColor(int);
int sceGuAmbient(int *);
int sceGuDrawBufferList(int, int *, int);
int sceGuScissor(int, int, int, int);
extern int g_ShadowSavedState;
extern int D_CC000;
extern int D_FF9B9B9B;

void Shadow_BeginPass(void)
{
    g_ShadowSavedState = sceGuGetAllStatus();
    sceGuDrawBufferList(1, &D_CC000, 0x80);
    sceGuScissor(0, 0, 0x80, 0x40);
    sceGuClearColor(0);
    sceGuDisable(1);
    sceGuDisable(4);
    sceGuDisable(6);
    sceGuDisable(0);
    sceGuDisable(7);
    sceGuAmbient(&D_FF9B9B9B);
}

#ifdef __cplusplus
}
#endif
