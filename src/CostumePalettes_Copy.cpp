struct CostumePalettes;
struct Palette;
extern "C" {

typedef int code(...);
int Palette_CopyIf16x32(...);

void CostumePalettes_Copy(CostumePalettes *param_1, Palette *palette, Palette *palette2, Palette *palette22)
{
    Palette_CopyIf16x32(param_1, palette);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x40), palette2);
    Palette_CopyIf16x32((void *)((int)param_1 + 0x80), palette22);
    return;
}
}
