struct S { int f0; int f4; };
void func_08918C88(struct S *); void func_08918CC0(struct S *);
int func_08918C38(struct S *o, int *out){ int r = 0; func_08918C88(o); *out = o->f4; func_08918CC0(o); return r; }
