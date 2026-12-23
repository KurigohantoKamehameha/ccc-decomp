struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool NameEntry_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool NameEntry_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return NameEntry_StateRefEquals(s, &x); }
