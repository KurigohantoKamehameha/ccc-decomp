struct S1;
struct S1 { char pad0[0x48]; int f48; char pad4C[0x4]; int f50; int f54; int f58; };
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" void func_088D5C84(S1* p0){ LayoutRes_Unload(p0->f54); TexBank_Free(p0->f50); func_088E5754(p0->f58); if (p0->f48 == 0) { return; } func_088E59CC(p0->f48); return; }
