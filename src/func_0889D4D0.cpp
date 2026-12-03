extern "C" {
typedef struct Q Q;
typedef struct T T;
struct Q { char pad[0x14]; unsigned char b18; };
struct T { char pad[0x230]; int m; char p234[0x244 - 0x234]; Q q; };
extern T *g_Sg; extern int func_089A31E8(int *, const char *); extern char D_089B91F8[1];
extern unsigned char func_0889D4D0(void){ T *t = g_Sg; if (!t) return 0; Q *q = &t->q; int r = 0; if (func_089A31E8(&t->m, D_089B91F8) != 0 && q->b18 == 0) r = 1; return r; }

}
