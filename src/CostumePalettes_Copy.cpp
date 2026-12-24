extern "C" {

typedef int code(...);
int Palette_CopyIf16x32(...);

void CostumePalettes_Copy(void *param_1, void *param_2, void *param_3, void *param_4)
{
    Palette_CopyIf16x32(param_1, param_2);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x40), param_3);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x80), param_4);
    return;
}
}
