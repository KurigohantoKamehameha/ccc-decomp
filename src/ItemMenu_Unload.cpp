extern "C" char D_08B64FF8[];
extern "C" char D_089B73C8[];
extern "C" int func_0889CBF8(int);
extern "C" int func_0888CE4C(int);
extern "C" int Layout_Release(int);
extern "C" int FileRef_Free(void*);
extern "C" int TexBank_Free(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A156C(int, void*, int);
extern "C" int ItemMenu_Unload(int p0){ func_0889CBF8((p0 + 2544)); func_0888CE4C((p0 + 2416)); Layout_Release((p0 + 80)); FileRef_Free((&D_08B64FF8)); TexBank_Free(0x135); ResTable_Remove(0x406); LayoutRes_Unload(0x406); int r7 = func_089A156C((p0 + 2700), (&D_089B73C8), 0); return r7; }
