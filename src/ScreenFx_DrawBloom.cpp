struct ScreenBuffers;
extern "C" {
int ScreenFx_DrawToBuffer(...);
int ScreenFx_BlurInto(...);
int ScreenFx_Smooth(...);
int sceGuColor(...);
int sceGuBlendFunc(...);
int sceGuSetStatus(...);

void ScreenFx_DrawBloom(ScreenBuffers *screenBuffers, unsigned int param_2, unsigned int param_3, int param_4)
{
    int param_1 = (int)screenBuffers;
    sceGuSetStatus(9, 1);
    sceGuColor(param_2 << 0x10 | param_2 << 8 | param_2);
    ScreenFx_DrawToBuffer(*(unsigned int *)(param_1 + 8), 0x100, *(unsigned int *)(param_1 + 4), 0x200, 0, 0);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(*(unsigned int *)(param_1 + 0xc), 0x80, *(unsigned int *)(param_1 + 8), 0x100, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuBlendFunc(0, 0, 10, 0, 0);
    ScreenFx_Smooth(*(unsigned int *)(param_1 + 0xc), 0x80, param_3);
    sceGuSetStatus(4, 0);
    sceGuColor(param_4 << 0x18 | 0xffffff);
    ScreenFx_DrawToBuffer(*(unsigned int *)(param_1 + 0x10), 0x80, *(unsigned int *)(param_1 + 0xc), 0x80, 0, 0);
    sceGuSetStatus(4, 1);
    sceGuSetStatus(2, 1);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    ScreenFx_BlurInto(*(unsigned int *)(param_1 + 0x10), 0x80, *(unsigned int *)(param_1 + 0xc), 0x80, 1, 2);
    sceGuSetStatus(2, 0);
    sceGuBlendFunc(0, 2, 10, 0, 0xffffffff);
    sceGuColor(0xffffffff);
    ScreenFx_DrawToBuffer(*(unsigned int *)(param_1 + 4), 0x200, *(unsigned int *)(param_1 + 0x10), 0x80, 0, 0);
    sceGuSetStatus(4, 0);
    sceGuSetStatus(9, 0);
    return;
}
}
