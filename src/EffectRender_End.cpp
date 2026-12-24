extern "C" {
extern int g_EffectSavedGuState;
extern int g_EffectSystem;
unsigned int *EffectCamera_GetProjection(unsigned int *param_1);
unsigned int *EffectCamera_GetView(unsigned int *param_1);
void sceGuSetAllStatus(unsigned int param_1);
void sceGuSetMatrix(unsigned int param_1, unsigned int param_2);

void EffectRender_End(void)

{
    unsigned int uVar1;
    unsigned char auStack_90[64];
    unsigned char auStack_50[64];

    EffectCamera_GetProjection((unsigned int *)auStack_90);
    sceGuSetMatrix(0, (unsigned int)auStack_90);
    uVar1 = (unsigned int)EffectCamera_GetView((unsigned int *)auStack_50);
    sceGuSetMatrix(1, uVar1);
    g_EffectSystem = g_EffectSystem & 0xfffffffd;
    sceGuSetAllStatus(g_EffectSavedGuState);
    return;
}
}
