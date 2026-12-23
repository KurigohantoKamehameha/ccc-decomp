struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool ItemMenu_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool ItemMenu_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return ItemMenu_StateRefEquals(s, &x); }
