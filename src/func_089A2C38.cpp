/* 0x089A2C38 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A2BFC(struct O *, const struct PMF *);
extern "C" bool func_089A2C38(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A2BFC(s, &x); }
