struct PMF { short d; short i; void *f; };
struct O;
extern "C" bool EquipMenu_StateRefEquals(struct O *, const struct PMF *);
extern "C" bool EquipMenu_IsState(struct O *s, struct PMF v){ struct PMF x, y; y = v; x = v; return EquipMenu_StateRefEquals(s, &x); }
