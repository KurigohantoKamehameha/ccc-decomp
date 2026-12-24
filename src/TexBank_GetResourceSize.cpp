struct A { int f0; int f4; int f8; int size; int p[4]; };
struct B { int f0; int size; int p[2]; };
struct Pack { int imageCount; int paletteCount; struct A *images; struct B *palettes; };
extern "C" {
int Size_Align16OrFail(int);
int TexBank_GetResourceSize(struct Pack *p) {
    if (!p) return 0;
    int n = Size_Align16OrFail(0x10);
    n += Size_Align16OrFail(p->imageCount * 0x20);
    for (int i = 0; i < p->imageCount; i++) n += Size_Align16OrFail(p->images[i].size);
    if (p->paletteCount) {
        n += Size_Align16OrFail(p->paletteCount * 0x10);
        for (int i = 0; i < p->paletteCount; i++) n += Size_Align16OrFail(p->palettes[i].size);
    }
    return n;
}
}
