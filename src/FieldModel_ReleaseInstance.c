struct E { char p[0x230]; unsigned char f230; char q[0x240 - 0x231]; };
struct O { struct E *f0; char p[0x494 - 4]; int f494; };
void func_0890298C(struct E *); void func_08902A34(struct E *);
void FieldModel_ReleaseInstance(struct O *o, struct E *p){ int i; for (i = 0; i < o->f494; i++) { if (&o->f0[i] != p) continue; o->f0[i].f230 = 0; func_0890298C(&o->f0[i]); func_08902A34(&o->f0[i]); break; } }
