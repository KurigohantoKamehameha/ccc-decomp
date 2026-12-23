struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool InfoMatrix_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool InfoMatrix_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return InfoMatrix_StateRefEquals(s, &x); }
