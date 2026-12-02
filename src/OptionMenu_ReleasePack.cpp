extern "C" char D_089B87F4[];
extern "C" char D_089B8660[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A264C(int, void*, int);
extern "C" int OptionMenu_ReleasePack(int p0){ Pak_Release((&D_089B87F4)); int r1 = func_089A264C((p0 + 2140), (&D_089B8660), 0); return r1; }
