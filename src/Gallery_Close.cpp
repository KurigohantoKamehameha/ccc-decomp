struct S { char pad[0x34]; unsigned char v; };
extern "C" S* g_Gallery;
extern "C" void Gallery_Close(void){ if (g_Gallery) { g_Gallery->v = 1; g_Gallery = 0; } }
