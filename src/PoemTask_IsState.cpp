struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool PoemTask_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool PoemTask_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return PoemTask_StateRefEquals(s, &x); }
