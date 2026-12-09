struct P { char p[0x10]; int f10; };
struct G { char p[0x49C]; unsigned char f49C; };
extern struct G D_08B65000;
void func_0888CD04(struct G *, int); void func_0888CCBC(struct G *);
int func_08889D80(int z, struct P *p){ struct G *g; if (!p) return -1; g = &D_08B65000; if (g->f49C == 1) { func_0888CD04(g, p->f10); func_0888CCBC(g); } return 0; }
