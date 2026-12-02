struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A0260(struct O *, const struct PMF *);
extern "C" bool func_089A029C(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A0260(s, &x); }
