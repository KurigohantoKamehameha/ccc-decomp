struct S1;
struct S1 { char pad0[0x48]; int f48; };
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int FileRef_Free(void*);
extern "C" int func_0880546C(int);
extern "C" int func_08890C1C(void*);
extern "C" int func_0888F038(S1* p0){ TexBank_Free(0x12D); ResTable_Remove(0x401); LayoutRes_Unload(0x401); FileRef_Free(((char*)p0 + 76)); func_0880546C(p0->f48); int r5 = func_08890C1C(((char*)p0 + 72)); return r5; }
