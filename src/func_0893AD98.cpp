/* 0x0893AD98 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct RT { char pad[0x4C]; int *tab; };
struct RS { char pad[0xD4]; struct RT *t; };
extern "C" int func_0893AD98(struct RS *s, int i){ if (i >= 0x7FFFFF00) i = s->t->tab[i - 0x7FFFFF00]; return i; }
