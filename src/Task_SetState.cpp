struct PMF { short d; short i; void *f; };
struct O;
extern "C" void Task_SetStateRef(struct O *, const struct PMF *, bool);
extern "C" void Task_SetState(struct O *s, struct PMF v, bool b){ struct PMF x, y; y = v; x = v; Task_SetStateRef(s, &x, b); }
