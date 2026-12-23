struct PMF { short d; short i; void *f; };
struct O;
extern "C" void OptionMenu_SetStateRef(struct O *, const struct PMF *, bool);
extern "C" void OptionMenu_SetState(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; OptionMenu_SetStateRef(s, &x, b); }
