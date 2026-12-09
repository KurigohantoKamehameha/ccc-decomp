struct L { char p[0x40]; };
struct Sub { char p[0x340]; struct L l[3]; };
struct O { char p[0x80]; struct Sub s; };
void func_08805648(void *); void func_0888CB38(struct O *); void func_08878E34(struct L *); void Layout_Release(void *);
void func_0888A518(struct O *o){ int i; func_08805648((char *)o + 0x480); func_0888CB38(o); for (i = 2; i >= 0; i--) func_08878E34(&o->s.l[i]); Layout_Release((char *)o + 0x180); Layout_Release((char *)o + 0x120); }
