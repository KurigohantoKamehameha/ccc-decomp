struct Sub { int battleId; unsigned flags; };
struct X { char pad[0x160]; Sub s; };
extern "C" X *Field_Get(void);
inline Sub *sub(){ X *x = Field_Get(); return x ? &x->s : 0; }
extern "C" bool FieldTrap_IsPoisonOn(void){ X *x = Field_Get(); if (x) { Sub *s = &x->s; if (s) return (s->flags & 0x40000) != 0; } return false; }
