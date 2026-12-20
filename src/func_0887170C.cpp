struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int Mob_Delete(int);
extern "C" void func_0887170C(S1* p0){ LayoutRes_Unload(0x46); TexBank_Free(0x10A); ResTable_Remove(0x1E); if (p0->f48 == 0) { return; } Mob_Delete(p0->f48); return; }
