extern "C" char D_089BA4EC[];
extern "C" int Pak_ReleaseByName(void*);
extern "C" int Pak_Release(void*);
extern "C" int Shop_ReleasePack(void){ Pak_ReleaseByName((&D_089BA4EC)); int r1 = Pak_Release((&D_089BA4EC)); return r1; }
