struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" void func_0887170C(S1* p0){ LayoutRes_Unload(0x46); TexBank_Free(0x10A); func_088E5754(0x1E); if (p0->f48 == 0) { return; } func_088E59CC(p0->f48); return; }
