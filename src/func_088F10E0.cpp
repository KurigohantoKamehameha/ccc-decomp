/* 0x088F10E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Binds a texture to a sprite: size, half size, mode 4. */
struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };
struct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };
extern "C" void func_088F10E0(Spr* s, Tex* t){ s->tex = t; s->w = t->hdr->w; s->h = t->hdr->h; s->hw = s->w >> 1; s->hh = s->h >> 1; s->f0 = 4; }
