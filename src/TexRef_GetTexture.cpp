struct TexHdr { unsigned short type; unsigned short x; unsigned short w; unsigned short h; };
struct Tex { int a, b; TexHdr* hdr; };
struct Spr { int f0; int w; int h; int hw; int hh; Tex* tex; };
extern "C" Tex* TexRef_GetTexture(Spr* s){ return s->tex; }
