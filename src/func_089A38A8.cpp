/* 0x089A38A8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct PMF { short d; short i; void *f; };
struct O;
extern "C" void func_089A3828(struct O *, const struct PMF *, bool);
extern "C" void func_089A38A8(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; func_089A3828(s, &x, b); }
