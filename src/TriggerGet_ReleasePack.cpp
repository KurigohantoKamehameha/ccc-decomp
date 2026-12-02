struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" char D_089BC238[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" int Pak_Release(void*);
extern "C" int TriggerGet_ReleasePack(S1* p0){ LayoutRes_Unload(0x47); TexBank_Free(0x108); func_088E5754(0x1F); if (!(p0->f48 == 0)) { func_088E59CC(p0->f48); } int r4 = Pak_Release((&D_089BC238)); return r4; }
