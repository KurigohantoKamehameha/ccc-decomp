/* 0x088F0FD8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Returns 4 for texture types 4-7, else 0. */
struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };
struct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };
extern "C" int func_088F0FD8(Spr* s){ int t = s->tex->hdr->type; if (t == 4 || t == 5 || t == 6 || t == 7) return 4; return 0; }
