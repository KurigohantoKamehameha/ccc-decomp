extern "C" char D_089B5038[];
extern "C" int D_08A28840;
extern "C" int Pak_ReleaseByName(void*);
extern "C" int Pak_Release(void*);
extern "C" int Equip_ReleasePack(void){ Pak_ReleaseByName((&D_089B5038)); int r1 = Pak_Release((&D_089B5038)); D_08A28840 = 0; return r1; }
