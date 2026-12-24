extern "C" char g_SgCharaTextExPath[];
extern "C" char D_089B9AF4[];
extern "C" char D_089B9A70[];
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*);
extern "C" void* SgChara_MakeTextExPath(int p0, int p1){ if (p1 != 0x8) { return 0; } memset((&g_SgCharaTextExPath), 0, 0x80); sprintf((&g_SgCharaTextExPath), (&D_089B9AF4), (&D_089B9A70)); return (&g_SgCharaTextExPath); }
