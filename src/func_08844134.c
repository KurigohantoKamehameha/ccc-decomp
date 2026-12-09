struct O { char p[0x18]; int f18; char q[0x12EC - 0x1C]; int f12EC; };
extern char D_089B0A68[1];
int func_08820DD4(int); int sprintf(char *, const char *, ...); int func_088F2840(char *);
void func_08844134(struct O *o){ char buf[256]; sprintf(buf, D_089B0A68, func_08820DD4(o->f18)); o->f12EC = func_088F2840(buf); }
