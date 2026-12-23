struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Sg_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Sg_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Sg_StateRefEquals(s, &x); }
