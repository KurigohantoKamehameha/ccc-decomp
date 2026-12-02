extern "C" char D_089B6964[];
extern "C" char D_089B64C0[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A0FAC(int, void*, int);
extern "C" int InfoMatrix_ReleasePack(int p0){ Pak_Release((&D_089B6964)); int r1 = func_089A0FAC((p0 + 4624), (&D_089B64C0), 0); return r1; }
