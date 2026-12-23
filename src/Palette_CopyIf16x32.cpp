struct H { unsigned short h0, h2; int a, b; void* fC; };
extern "C" int Palette_GetKind(H*);
extern "C" int Palette_Copy16x32(H*, void*);
extern "C" int Palette_CopyIf16x32(void* x, H* h){ if (!h) return 0; if (Palette_GetKind(h) != 1) return 0; return Palette_Copy16x32(h, x); }
