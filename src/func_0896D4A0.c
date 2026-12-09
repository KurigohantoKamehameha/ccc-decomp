struct C { float r, g, b, a; };
struct O { char p[0x130]; struct C col; };
extern char func_0895B1CC[];
struct O *func_08956708(int, int, void *);
void func_0896D4A0(int n){ struct O *o = func_08956708(0x22C3001, 1, func_0895B1CC); if (o) { struct C c; c.r = 1.0f; c.g = 1.0f; c.b = 1.0f; c.a = (float)n * 0.25f; o->col = c; } }
