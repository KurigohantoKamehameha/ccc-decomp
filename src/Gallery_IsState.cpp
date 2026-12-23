struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Gallery_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Gallery_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Gallery_StateRefEquals(s, &x); }
