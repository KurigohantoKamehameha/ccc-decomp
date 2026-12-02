struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A069C(struct O *, const struct PMF *, bool);
extern "C" void func_089A071C(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A069C(s, &x, b); }
