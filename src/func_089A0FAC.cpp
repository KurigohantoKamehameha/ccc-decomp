struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A0F2C(struct O *, const struct PMF *, bool);
extern "C" void func_089A0FAC(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A0F2C(s, &x, b); }
