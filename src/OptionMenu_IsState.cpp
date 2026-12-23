struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool OptionMenu_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool OptionMenu_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return OptionMenu_StateRefEquals(s, &x); }
