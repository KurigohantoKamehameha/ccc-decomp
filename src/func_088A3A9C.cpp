extern "C" int g_Sound;
extern "C" char D_089B9F40[];
extern "C" int Layout_Release(int);
extern "C" int Sound_FreeBank(int, int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A3694(int, void*, int);
extern "C" int func_088A3A9C(int p0){ Layout_Release((p0 + 80)); Sound_FreeBank(g_Sound, 0xD); TexBank_Free(0x266); ResTable_Remove(0x428); LayoutRes_Unload(0x428); int r5 = func_089A3694((p0 + 496), (&D_089B9F40), 0); return r5; }
