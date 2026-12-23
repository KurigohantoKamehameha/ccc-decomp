struct R { char a, b, c; unsigned char ok; };
struct T { char p[0x90]; short f90; char q[0xDC - 0x92]; void *fDC; void *fE0; void *fE4; void *fE8; char r[0xF6 - 0xEC]; unsigned short fF6; };
struct O { char p[0xB0]; char fB0[4]; };
extern char D_089BD554[1]; extern unsigned short D_08A1FA48; extern char func_088BBBEC[], func_088BBBE4[];
int func_088B6CEC(void *); struct R Layout_GetPartColorNamed(void *, char *); struct T *EffectSystem_Create(int, int);
void Poem_UpdateLight(struct O *o){ if (func_088B6CEC(o->fB0) % 5 == 0) { struct R r; struct T *t; r = Layout_GetPartColorNamed(o->fB0, D_089BD554); if (r.ok && (t = EffectSystem_Create(0x2032230, 1))) { t->f90 |= 0x4000; t->fDC = func_088BBBEC; t->fE4 = o; t->fE0 = func_088BBBE4; t->fE8 = o; t->fF6 |= D_08A1FA48; } } }
