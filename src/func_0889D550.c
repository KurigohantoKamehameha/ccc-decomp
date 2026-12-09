struct P { int a[5]; unsigned char b, c, d, e; };
struct O { char p[0x230]; char f230[0x14]; struct P f244; };
extern struct O *g_Sg;
void func_089A30C8(void *, struct P *);
void func_0889D550(void){ if (g_Sg) { struct P p; struct O *o = g_Sg; p.a[0] = o->f244.a[0]; p.a[1] = o->f244.a[1]; p.a[2] = o->f244.a[2]; p.a[3] = o->f244.a[3]; p.a[4] = o->f244.a[4]; p.b = o->f244.b; p.c = o->f244.c; p.d = o->f244.d; p.e = o->f244.e; p.b = 1; func_089A30C8(o->f230, &p); } }
