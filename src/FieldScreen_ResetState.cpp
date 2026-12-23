extern "C" char D_08B6CD40[];
extern "C" char D_08B6CD78[];
extern "C" int memset(void*, int, int);
extern "C" int func_0893CB6C();
extern "C" int FieldScreen_ResetState(void){ memset((&D_08B6CD40), 0, 0x38); memset((&D_08B6CD78), 0, 0x48); int r2 = func_0893CB6C(); return r2; }
