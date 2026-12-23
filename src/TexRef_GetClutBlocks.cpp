struct H { unsigned short h0, h2; };
struct R { int pad[3]; H* fC; };
struct O { unsigned int f0; int pad[4]; R* f14; };
extern "C" int TexRef_GetClutBlocks(O* o){ H* h; int n; if (!(o->f0 & 4)) return 0; h = o->f14->fC; n = h->h2 / 16; if (h->h0 == 3) n *= 2; if (n > 32) n = 32; return n; }
