struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A4840(struct O *, const struct PMF *, bool);
extern "C" void func_089A48C0(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A4840(s, &x, b); }
