struct P { char p[0x50]; int f50; };
struct Sub { struct P *p; };
struct O { char p[0xF4]; struct Sub fF4; };
extern unsigned char D_08A285E0;
int func_088423E0(struct P *);
int func_0884CCF4(struct O *o){ struct Sub *s = &o->fF4; int r = 0; if (s->p->f50 == 0x1F) D_08A285E0 = 1; if (D_08A285E0 && func_088423E0(s->p)) r = 1; return r; }
