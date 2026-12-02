extern "C" char D_089B74E8[];
extern "C" char D_089B73D0[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A156C(int, void*, int);
extern "C" int ItemMenu_ReleasePack(int p0){ Pak_Release((&D_089B74E8)); int r1 = func_089A156C((p0 + 2700), (&D_089B73D0), 0); return r1; }
