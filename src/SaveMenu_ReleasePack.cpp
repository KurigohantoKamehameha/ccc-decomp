extern "C" char D_089B905C[];
extern "C" char D_089B8ED8[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A2DD0(int, void*, int);
extern "C" int SaveMenu_ReleasePack(int p0){ Pak_Release((&D_089B905C)); int r1 = func_089A2DD0((p0 + 332), (&D_089B8ED8), 0); return r1; }
