struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Shop_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Shop_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Shop_StateRefEquals(s, &x); }
