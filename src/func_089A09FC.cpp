/* 0x089A09FC — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A097C(struct O *, const struct PMF *, bool);
extern "C" void func_089A09FC(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A097C(s, &x, b); }
