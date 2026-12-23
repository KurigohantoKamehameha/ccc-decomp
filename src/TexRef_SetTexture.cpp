struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };
struct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };
extern "C" void TexRef_SetTexture(Spr* s, Tex* t){ s->tex = t; s->w = t->hdr->w; s->h = t->hdr->h; s->hw = s->w >> 1; s->hh = s->h >> 1; s->f0 = 4; }
