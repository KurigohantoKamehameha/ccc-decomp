struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_0880555C(void*);
extern "C" int func_0880546C(int);
extern "C" int func_08890C1C(void*);
extern "C" int func_0888F038(S1* p0){ TexBank_Free(0x12D); func_088E5754(0x401); LayoutRes_Unload(0x401); func_0880555C(((char*)p0 + 76)); func_0880546C(p0->f48); int r5 = func_08890C1C(((char*)p0 + 72)); return r5; }
