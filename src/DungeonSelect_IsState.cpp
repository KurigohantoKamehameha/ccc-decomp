struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool DungeonSelect_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool DungeonSelect_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return DungeonSelect_StateRefEquals(s, &x); }
