extern "C" char D_089B52D0[];
extern "C" int Layout_Release(int);
extern "C" int ResTable_Remove(int);
extern "C" int LayoutRes_Unload(int);
extern "C" int func_089A09FC(int, void*, int);
extern "C" int func_08878B34(int p0){ Layout_Release((p0 + 80)); ResTable_Remove(0x438); LayoutRes_Unload(0x438); int r3 = func_089A09FC((p0 + 176), (&D_089B52D0), 0); return r3; }
