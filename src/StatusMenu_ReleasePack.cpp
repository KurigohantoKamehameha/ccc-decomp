extern "C" char D_089BB0F4[];
extern "C" char D_089BAD00[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A40B0(int, void*, int);
extern "C" int StatusMenu_ReleasePack(int p0){ Pak_Release((&D_089BB0F4)); int r1 = func_089A40B0((p0 + 3980), (&D_089BAD00), 0); return r1; }
