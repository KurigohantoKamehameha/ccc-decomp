struct U { char p[0x23D]; signed char f23D; };
struct O { char p[0xE0]; char fE0[0xC]; void *fEC; unsigned short fF0; };
void func_08947A50(void *); void *func_089479AC(int); struct U *func_0894D2C0(void *); struct U *func_0894D320(void *); void func_08949F00(struct U *, struct O *, int);
void func_08941524(struct O *o){ unsigned short i = 0; struct U *u; if (o->fEC) { func_08947A50(o->fEC); o->fEC = 0; } o->fEC = func_089479AC(o->fF0 * 0x60); for (u = func_0894D2C0(o->fE0); u; u = func_0894D320(o->fE0)) { if (u->f23D & 8) { func_08949F00(u, o, i * 4); i++; } } }
