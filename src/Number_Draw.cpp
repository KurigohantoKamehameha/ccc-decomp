extern "C" {
extern char g_NumberDigitImages[1];
void Number_DrawEx(int param_1, float *param_2, float *param_3, int param_4, int param_5, unsigned int param_6,
    int param_7, int param_8, int iStackX_0, unsigned int uStackX_4, int iStackX_8);

void Number_Draw(void *pos, int value, int width, unsigned int align, int color, int layer, int prio)
{
    float local_20[4];

    local_20[0] = 12.0;
    local_20[1] = 20.0;
    Number_DrawEx((int)g_NumberDigitImages, local_20, (float *)pos, value, width, align, color, layer, prio, 0, 0);
    return;
}
}
