extern "C" {
extern int D_08A29AB0;
unsigned int Gfx_DrawPoly(float param_1, float param_2, void *param_3, unsigned int param_4, int param_5,
    unsigned int param_6, int param_7, int param_8);

void SaveDialogTask_Draw(int param_1)

{
    if (*(unsigned char *)(param_1 + 0x690) != '\0') {
        Gfx_DrawPoly(0.0, 0.0, &D_08A29AB0, 0, 0, 0xffffffff, 2, 0);
    }
    return;
}
}
