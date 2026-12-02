struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool func_089A0508(struct O *, const struct PMF *);
extern "C" bool func_089A0544(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return func_089A0508(s, &x); }
