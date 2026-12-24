extern "C" {
extern int g_ShadowSavedState;
void sceGuDisable(unsigned int param_1);
unsigned int sceGuGetAllStatus(void);
void sceGuShadeModel(unsigned int param_1);
void sceGuTexMode(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
void sceGuAmbient(unsigned int param_1);
void sceGuBlendFunc(int param_1, unsigned int param_2, int param_3, unsigned int param_4, unsigned int param_5);
void sceGuDepthMask(unsigned int param_1);
void sceGuEnable(unsigned int param_1);
void sceGuTexFilter(unsigned int param_1, int param_2);
void sceGuTexFunc(unsigned int param_1, int param_2);
void sceGuTexMapMode(unsigned int param_1, unsigned int param_2, int param_3);
void sceGuTexProjMapMode(unsigned int param_1);
void sceGuTexWrap(unsigned int param_1, int param_2);

void Shadow_BeginDraw(void *arg)
{
    g_ShadowSavedState = sceGuGetAllStatus();
    sceGuEnable(1);
    sceGuTexFilter(1, 1);
    sceGuShadeModel(0);
    sceGuTexWrap(1, 1);
    sceGuEnable(0);
    sceGuEnable(4);
    sceGuDisable(5);
    sceGuDisable(6);
    sceGuDisable(7);
    sceGuDepthMask(1);
    sceGuBlendFunc(2, 2, 10, 0, 0xffffffff);
    sceGuTexFunc(0, 0);
    sceGuTexMode(1, 0, 0, 0);
    sceGuTexMapMode(1, 0, 0);
    sceGuTexProjMapMode(0);
    sceGuAmbient(0xff9b9b9b);
    return;
}
}
