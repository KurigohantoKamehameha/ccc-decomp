extern "C" char D_089B89D8[];
extern "C" int Layout_Release(int);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A28EC(int, void*, int);
extern "C" int func_0889753C(int p0){ Layout_Release((p0 + 80)); TexBank_Free(0x192); ResTable_Remove(0x443); LayoutRes_Unload(0x443); int r4 = func_089A28EC((p0 + 176), (&D_089B89D8), 0); return r4; }
