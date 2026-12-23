struct H { int a, b; void* h; };
extern "C" void GlyphMap_Unload(H*); extern "C" void Mem_Free(void*);
extern "C" void GlyphMap_Dtor(H* h, int flag){ if (h) { GlyphMap_Unload(h); if (flag & 1) Mem_Free(h); } }
