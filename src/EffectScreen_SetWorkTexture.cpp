extern "C" {
extern int g_EffectWorkBuffer;
void sceGuTexMode(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
void sceGuTexImage(int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4, unsigned int param_5);
void sceGuScissor(unsigned int param_1, unsigned int param_2, unsigned int param_3, unsigned int param_4);
void sceGuTexFilter(unsigned int param_1, int param_2);
void sceGuTexFunc(unsigned int param_1, int param_2);

void EffectScreen_SetWorkTexture(unsigned int param_1, unsigned int param_2)

{
    if (g_EffectWorkBuffer != 0) {
        sceGuTexFunc(0, 0);
        sceGuTexFilter(1, 1);
        sceGuTexMode(1, 0, 0, 0);
        sceGuTexImage(0, param_1, param_2, param_1, g_EffectWorkBuffer);
        sceGuScissor(0, 0, 0x1e0, 0x110);
    }
    return;
}
}
