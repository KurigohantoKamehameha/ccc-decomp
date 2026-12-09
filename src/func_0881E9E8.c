struct O { char p[0x250]; int f250[4]; };
int func_088F83A0(int); int func_088F7EEC(int, int);
int func_0881E9E8(struct O *o, int i, int *out, int a, unsigned char flag, unsigned char b){ int r = 1; if (o && !flag && o->f250[i]) { *out = func_088F83A0(o->f250[i]); return r; } *out = func_088F7EEC(a, b); return r; }
