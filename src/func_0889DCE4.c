struct P { int a[5]; unsigned char b; unsigned char on; unsigned char c; unsigned char d; };
struct O { char p[0x230]; char f230[0x14]; int f244[5]; unsigned char f258; unsigned char f259; unsigned char f25A; unsigned char f25B; };
void func_089A30C8(void *, struct P *);
void func_0889DCE4(struct O *o){ struct P p; p.a[0] = o->f244[0]; p.a[1] = o->f244[1]; p.a[2] = o->f244[2]; p.a[3] = o->f244[3]; p.a[4] = o->f244[4]; p.b = o->f258; p.c = o->f25A; p.d = o->f25B; p.on = 1; func_089A30C8(o->f230, &p); }
