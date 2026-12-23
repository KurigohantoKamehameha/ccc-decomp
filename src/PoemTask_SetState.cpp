struct PMF { short d; short i; void *f; };
struct O;
extern "C" void PoemTask_SetStateRef(struct O *, const struct PMF *, bool);
extern "C" void PoemTask_SetState(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; PoemTask_SetStateRef(s, &x, b); }
