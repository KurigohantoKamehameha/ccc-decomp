struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Shop_PrevStateRefEquals(struct O *, const struct PMF *);
extern "C" bool Shop_IsPrevState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Shop_PrevStateRefEquals(s, &x); }
