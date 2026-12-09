struct O;
extern void *D_08A27468;
void *Battle_Get(void); int func_08866618(struct O *, int); void func_0882DDF8(void *, int, int, float, float);
int func_08867108(struct O *o, int a, int b, int k, float x, float y){ int r; if (!Battle_Get()) return 0; r = func_08866618(o, k); if (r) func_0882DDF8(D_08A27468, a, b, x, y); return r; }
