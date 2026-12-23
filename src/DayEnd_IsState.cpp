struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool DayEnd_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool DayEnd_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return DayEnd_StateRefEquals(s, &x); }
