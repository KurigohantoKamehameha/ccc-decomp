struct S1;
struct S1 { char pad0[0x90C]; int f90C; };
extern "C" int Layout_Release(void*);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_0883CB0C();
extern "C" int func_08857B30(S1* p0){ Layout_Release(((char*)p0 + 864)); TexBank_Free(0x1F8); ResTable_Remove(0x7D2); LayoutRes_Unload(0x7DA); int r4 = func_0883CB0C(); p0->f90C = -1; return r4; }
