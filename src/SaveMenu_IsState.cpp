struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool SaveMenu_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool SaveMenu_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return SaveMenu_StateRefEquals(s, &x); }
