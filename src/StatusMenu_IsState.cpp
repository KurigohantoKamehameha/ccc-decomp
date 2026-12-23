struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool StatusMenu_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool StatusMenu_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return StatusMenu_StateRefEquals(s, &x); }
