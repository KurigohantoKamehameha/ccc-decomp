struct X { int a, b; int f8; };
struct O { char p[0xC8]; short fC8; short fCA; char q[0x1A4 - 0xCC]; void *f1A4; int f1A8; char r[0x23C - 0x1AC]; signed char f23C; };
struct X *func_08944184(void); void *func_0895354C(int, int); void func_089482E8(void *); int func_08953544(int, int);
void func_0894948C(struct O *o){ int s; void *p; o->f23C |= 4; s = func_08944184()->f8; p = o->f1A4 = func_0895354C(s, o->fC8); if (p) { func_089482E8(p); if (o->fCA >= 0) o->f1A8 = func_08953544(s, o->fC8); } }
