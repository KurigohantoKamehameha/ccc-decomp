struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A42FC(struct O *, const struct PMF *, bool);
extern "C" void func_089A437C(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A42FC(s, &x, b); }
