struct PMF { short d; short i; void *f; };
struct O;
extern "C" void StatusMenu_SetStateRef(struct O *, const struct PMF *, bool);
extern "C" void StatusMenu_SetState(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; StatusMenu_SetStateRef(s, &x, b); }
