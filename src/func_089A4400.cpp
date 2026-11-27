/* 0x089A4400 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A43C4(struct O *, const struct PMF *);
extern "C" bool func_089A4400(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A43C4(s, &x); }
