extern "C" char D_089BC9A4[];
extern "C" char D_089BC798[];
extern "C" int Pak_Release(void*);
extern "C" int func_089A4594(int, void*, int);
extern "C" int DungeonSelect_ReleasePack(int p0){ Pak_Release((&D_089BC9A4)); int r1 = func_089A4594((p0 + 272), (&D_089BC798), 0); return r1; }
