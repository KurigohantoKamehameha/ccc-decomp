struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Osioki_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Osioki_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Osioki_StateRefEquals(s, &x); }
