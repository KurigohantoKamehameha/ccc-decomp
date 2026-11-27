/* 0x089A0AE4 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A0AA8(struct O *, const struct PMF *);
extern "C" bool func_089A0AE4(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A0AA8(s, &x); }
