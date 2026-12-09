struct O { char p[0x270]; int f270; };
int func_088F8C7C(int, int); int func_088F89AC(int, void *);
int func_0881EA74(struct O *o, int *out, int a, unsigned char flag){ int r = 1; if (o && !flag && o->f270) { *out = func_088F8C7C(o->f270, a); return r; } *out = func_088F89AC(a, 0); return r; }
