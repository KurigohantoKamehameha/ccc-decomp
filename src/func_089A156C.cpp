/* 0x089A156C — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A14EC(struct O *, const struct PMF *, bool);
extern "C" void func_089A156C(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A14EC(s, &x, b); }
