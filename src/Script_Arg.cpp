struct RT { char pad[0x4C]; int *tab; };
struct RS { char pad[0xD4]; struct RT *t; };
extern "C" int Script_Arg(struct RS *s, int i){ if (i >= 0x7FFFFF00) i = s->t->tab[i - 0x7FFFFF00]; return i; }
