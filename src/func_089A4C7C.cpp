/* 0x089A4C7C — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A4C40(struct O *, const struct PMF *);
extern "C" bool func_089A4C7C(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A4C40(s, &x); }
