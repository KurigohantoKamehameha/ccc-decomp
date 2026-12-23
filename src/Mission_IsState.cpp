struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Mission_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Mission_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Mission_StateRefEquals(s, &x); }
