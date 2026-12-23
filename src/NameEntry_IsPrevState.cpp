struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool NameEntry_PrevStateRefEquals(struct O *, const struct PMF *);
extern "C" bool NameEntry_IsPrevState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return NameEntry_PrevStateRefEquals(s, &x); }
