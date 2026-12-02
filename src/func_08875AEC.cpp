extern "C" char D_08B64F88[];
extern "C" char D_089B4F50[];
extern "C" int func_0888CE4C(int);
extern "C" int Layout_Release(int);
extern "C" int func_0880555C(void*);
extern "C" int TexBank_Free(int);
extern "C" int func_088E5754(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int Task_SetState(int, void*, int);
extern "C" int func_08875AEC(int p0){ func_0888CE4C((p0 + 2176)); Layout_Release((p0 + 80)); func_0880555C((&D_08B64F88)); TexBank_Free(0x132); func_088E5754(0x413); LayoutRes_Unload(0x413); int r6 = Task_SetState((p0 + 2284), (&D_089B4F50), 0); return r6; }
