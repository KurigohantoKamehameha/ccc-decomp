extern "C" char D_08B64FF0[];
extern "C" int func_0880555C(void*);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int InfoMatPop_Unload(void){ func_0880555C((&D_08B64FF0)); TexBank_Free(0x139); func_088E5754(0x412); int r3 = LayoutRes_Unload(0x412); return r3; }
