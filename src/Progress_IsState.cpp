struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool Progress_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool Progress_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return Progress_StateRefEquals(s, &x); }
