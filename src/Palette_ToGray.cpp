extern "C" int Palette_GetColorCount(void *);
extern "C" void Palette_ColorToGray(void *, void *, int, int);

extern "C" void Palette_ToGray(void *a, void *b, int c)
{
    int n = Palette_GetColorCount(a);
    for (int i = 0; i < n; i++)
        Palette_ColorToGray(a, b, c, i);
}
