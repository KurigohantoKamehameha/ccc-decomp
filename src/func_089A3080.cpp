struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A3000(struct O *, const struct PMF *, bool);
extern "C" void func_089A3080(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A3000(s, &x, b); }
