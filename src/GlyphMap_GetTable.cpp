struct H { int a, b; void* h; };
extern "C" void* GlyphMap_GetTable(H* h){ return h->h; }
