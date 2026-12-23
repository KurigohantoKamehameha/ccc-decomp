struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool DeadEnd_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool DeadEnd_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return DeadEnd_StateRefEquals(s, &x); }
