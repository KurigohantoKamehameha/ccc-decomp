extern "C" { extern int g_ArrayHeaderSize; void *Heap3_NewArrayTagged(unsigned, int); void *func_0898854C(char *, int, int, void (*)(void), int); void *__vec_new(int, int, int, void (*)(void)); }
extern "C" { void *Mem_New(unsigned); void *Heap3_NewTagged(unsigned, int); struct Hd; int Palette_GetKind(Hd *); void *Palette16x16_Ctor(void *); void *Palette16x32_Ctor(void *); void *Palette256x16_Ctor(void *); void *Palette256x32_Ctor(void *); int Palette_Copy16x16(Hd *, void *); int Palette_Copy16x32(Hd *, void *); int Palette_Copy256x16(Hd *, void *); int Palette_Copy256x32(Hd *, void *); void PaletteSlot_Ctor(void); }
struct Base { static void *operator new(unsigned n) { return Mem_New(n); } static void *operator new(unsigned n, int k) { return Heap3_NewTagged(n, k); } };
struct P0 : Base { char b[0x20]; P0() { Palette16x16_Ctor(this); } };
struct P1 : Base { char b[0x40]; P1() { Palette16x32_Ctor(this); } };
struct P2 : Base { char b[0x200]; P2() { Palette256x16_Ctor(this); } };
struct P3 : Base { char b[0x400]; P3() { Palette256x32_Ctor(this); } };
struct Slot { void *p; int k; };
struct T { char p[12]; Hd *h; };
struct E { char p[20]; T *t; };
struct O { Slot *s; int n; };
inline Slot *NewPool(int m) { Slot *r = 0; int n; int p = (int)Heap3_NewArrayTagged((n = m) * 8 + g_ArrayHeaderSize, 1); if (p) { int zd = g_ArrayHeaderSize; r = (Slot *)func_0898854C((char *)(p + zd), n, 8, PaletteSlot_Ctor, 0); } return r; }
extern "C" int PaletteList_CopyFromTextures(O *o, E *e, int n, unsigned char pooled)
{
    if (!e || n <= 0) return 0;
    Slot *s;
    if (pooled) s = NewPool(n);
    else s = (Slot *)__vec_new(0, n, 8, PaletteSlot_Ctor);
    if (!s) return 0;
    o->s = s;
    o->n = n;
    for (int i = 0; i < n; i++) {
        Hd *h = e[i].t->h;
        int k = Palette_GetKind(h);
        switch (k) {
        case 0: { P0 *p; if (pooled) p = new (1) P0; else p = new P0; if (p && Palette_Copy16x16(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 1: { P1 *p; if (pooled) p = new (1) P1; else p = new P1; if (p && Palette_Copy16x32(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 2: { P2 *p; if (pooled) p = new (1) P2; else p = new P2; if (p && Palette_Copy256x16(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        case 3: { P3 *p; if (pooled) p = new (1) P3; else p = new P3; if (p && Palette_Copy256x32(h, p)) o->s[i].p = p; o->s[i].k = k; break; }
        }
    }
    return 1;
}
