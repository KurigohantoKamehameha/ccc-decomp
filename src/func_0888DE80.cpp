struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int func_08805648(void*);
extern "C" int func_0888CE4C(void*);
extern "C" int LayoutRes_Unload(int);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int func_088E59CC(int);
extern "C" void func_0888DE80(S1* p0){ func_08805648(((char*)p0 + 176)); func_0888CE4C(((char*)p0 + 80)); LayoutRes_Unload(0x4B); TexBank_Free(0x105); func_088E5754(0x22); if (!(p0->f48 == 0)) { func_088E59CC(p0->f48); } return; }
