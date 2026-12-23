struct Sub { int f0; unsigned f4; };
struct X { char pad[0x160]; Sub s; };
extern "C" X *Field_Get(void);
inline Sub *sub(){ X *x = Field_Get(); return x ? &x->s : 0; }
extern "C" void FieldTrap_ClearPoisonOn(void){ X *x = Field_Get(); if (x) { Sub *s = &x->s; if (s) s->f4 &= ~0x40000; } }
