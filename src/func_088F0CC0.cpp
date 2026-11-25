/* 0x088F0CC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sprite texture getter. */
struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };
struct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };
extern "C" Tex* func_088F0CC0(Spr* s){ return s->tex; }
