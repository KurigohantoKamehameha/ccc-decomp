struct S1;
struct S2;
struct S1 { char pad0[0x48]; S2* f48; };
struct S2 { char pad0[0x48]; int f48; };
extern "C" S1* g_SystemDialog;
extern "C" char g_Save[];
extern "C" char D_67410[];
extern "C" int memcpy(void*, int, void*);
extern "C" int func_088071C8();
extern "C" void func_0880731C(void){ memcpy((&g_Save), (g_SystemDialog->f48->f48 + 8), (&D_67410)); func_088071C8(); return; }
