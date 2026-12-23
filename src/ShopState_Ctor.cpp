struct PMF { int a; int b; };
extern "C" void *memset(void *, int, unsigned int);
struct O { struct PMF p; struct PMF q; int f10; int f14, f18, f1C, f20, f24, f28, f2C, f30, f34, f38; char buf[0x30]; unsigned char f6C, f6D, f6E, f6F, f70; };
extern "C" struct PMF D_089BA590;
extern "C" struct O *ShopState_Ctor(struct O *s){ s->p = D_089BA590; s->q = D_089BA590; s->f10 = 0; s->f14 = 0; s->f18 = 0; s->f1C = 0; s->f20 = 0; s->f24 = 0; s->f28 = 0; s->f2C = 1; s->f30 = 0; s->f34 = 0; s->f38 = 0; s->f6C = 1; s->f6D = 0; s->f6E = 0; s->f6F = 0; s->f70 = 0; memset(s->buf, 0, sizeof(s->buf)); return s; }
