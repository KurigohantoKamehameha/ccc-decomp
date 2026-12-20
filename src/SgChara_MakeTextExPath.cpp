extern "C" char D_08A2DFF0[];
extern "C" char D_089B9AF4[];
extern "C" char D_089B9A70[];
extern "C" int memset(void*, int, int);
extern "C" int sprintf(void*, void*, void*);
extern "C" void* SgChara_MakeTextExPath(int p0, int p1){ if (p1 != 0x8) { return 0; } memset((&D_08A2DFF0), 0, 0x80); sprintf((&D_08A2DFF0), (&D_089B9AF4), (&D_089B9A70)); return (&D_08A2DFF0); }
