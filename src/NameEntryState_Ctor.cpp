struct PMF { int a; int b; };
extern "C" void *memset(void *, int, unsigned int);
struct O { struct PMF p; struct PMF q; int f10; int f14; char a[12]; char b[12]; char c[12]; unsigned char f3C, f3D; };
extern "C" struct PMF D_089B84C0;
extern "C" struct O *NameEntryState_Ctor(struct O *s){ s->p = D_089B84C0; s->q = D_089B84C0; s->f10 = 0; s->f14 = 0; memset(s->a, 0, sizeof(s->a)); memset(s->b, 0, sizeof(s->b)); memset(s->c, 0, sizeof(s->c)); s->f3C = 0; s->f3D = 0; return s; }
