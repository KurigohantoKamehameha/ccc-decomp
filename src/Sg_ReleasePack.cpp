extern "C" char D_089B9970[];
extern "C" char D_089B9228[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A3080(int, void*, int);
extern "C" int Sg_ReleasePack(int p0){ Pak_Release((&D_089B9970)); int r1 = func_089A3080((p0 + 560), (&D_089B9228), 0); return r1; }
