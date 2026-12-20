extern "C" char D_089B7D38[];
extern "C" int Layout_Release(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A1A74(int, void*, int);
extern "C" int func_0888DA3C(int p0){ Layout_Release((p0 + 80)); TexBank_Free(0x272); ResTable_Remove(0x43E); LayoutRes_Unload(0x43E); int r4 = func_089A1A74((p0 + 176), (&D_089B7D38), 0); return r4; }
