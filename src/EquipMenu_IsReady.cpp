struct Q { char pad[0x18]; unsigned char b18; };
struct T { char pad[0x8EC]; int m; char p8f0[0x900 - 0x8F0]; Q q; };
extern "C" T *D_08B64F80; extern "C" int EquipMenu_IsState(int *, const char *); extern "C" char D_089B4F30[1];
extern "C" unsigned char EquipMenu_IsReady(void){ T *t = D_08B64F80; if (!t) return 0; Q *q = &t->q; int r = 0; if (EquipMenu_IsState(&t->m, D_089B4F30) != 0 && q->b18 == 0) r = 1; return r; }
