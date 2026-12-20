extern "C" int g_Sound;
extern "C" char D_089BBBE8[];
extern "C" int Layout_Release(int);
extern "C" int Sound_FreeBank(int, int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A437C(int, void*, int);
extern "C" int func_088C0258(int p0){ Layout_Release((p0 + 80)); Sound_FreeBank(g_Sound, 0x7); TexBank_Free(0x271); ResTable_Remove(0x43D); LayoutRes_Unload(0x43D); int r5 = func_089A437C((p0 + 176), (&D_089BBBE8), 0); return r5; }
