struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Advice_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Advice_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Advice_StateRefEquals(s, &x); }
