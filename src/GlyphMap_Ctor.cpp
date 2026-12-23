struct H { int a, b; void* h; };
extern "C" H* GlyphMap_Ctor(H* h){ h->h = 0; return h; }
