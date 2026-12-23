struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool MyRoom_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool MyRoom_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return MyRoom_StateRefEquals(s, &x); }
