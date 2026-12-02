extern "C" char D_089B6268[];
extern "C" char D_089B53A8[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A0C98(int, void*, int);
extern "C" int Gallery_ReleasePack(int p0){ Pak_Release((&D_089B6268)); int r1 = func_089A0C98((p0 + 256), (&D_089B53A8), 0); return r1; }
