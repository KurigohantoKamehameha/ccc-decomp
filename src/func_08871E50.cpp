extern "C" char D_089B2BE0[];
extern "C" int Layout_Release(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A01D8(int, void*, int);
extern "C" int func_08871E50(int p0){ Layout_Release((p0 + 80)); TexBank_Free(0x194); ResTable_Remove(0x444); LayoutRes_Unload(0x444); int r4 = func_089A01D8((p0 + 176), (&D_089B2BE0), 0); return r4; }
