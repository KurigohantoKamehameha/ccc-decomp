struct Q { char pad[0x18]; unsigned char b18; };
struct T { char pad[0x8EC]; int m; char p8f0[0x900 - 0x8F0]; Q q; };
extern "C" T *g_EquipMenu; extern "C" int EquipMenu_IsState(int *, const char *); extern "C" char EquipMenu_UpdateMain_method[1];
extern "C" unsigned char EquipMenu_IsReady(void){ T *t = g_EquipMenu; if (!t) return 0; Q *q = &t->q; int r = 0; if (EquipMenu_IsState(&t->m, EquipMenu_UpdateMain_method) != 0 && q->b18 == 0) r = 1; return r; }
