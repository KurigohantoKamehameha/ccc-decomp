struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool SvtSelect_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool SvtSelect_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return SvtSelect_StateRefEquals(s, &x); }
