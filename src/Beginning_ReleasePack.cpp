struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int g_Sound;
extern "C" char D_089BC468[];
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Sound_FreeBank(int, int);
extern "C" int Mob_Delete(int);
extern "C" int Pak_Release(void*);
extern "C" int Beginning_ReleasePack(S1* p0){ LayoutRes_Unload(0x45); TexBank_Free(0x10B); ResTable_Remove(0x1D); Sound_FreeBank(g_Sound, 0x91); Sound_FreeBank(g_Sound, 0xA9); if (!(p0->f48 == 0)) { Mob_Delete(p0->f48); } int r6 = Pak_Release((&D_089BC468)); return r6; }
