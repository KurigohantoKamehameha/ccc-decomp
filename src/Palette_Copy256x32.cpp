struct H { unsigned short h0, h2; int a, b; void* fC; };
extern "C" int Palette_GetKind(H*);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" int Palette_Copy256x32(H* h, void* dst){ if (!dst) return 0; if (Palette_GetKind(h) != 3) return 0; memcpy(dst, h->fC, 0x400); return 1; }
