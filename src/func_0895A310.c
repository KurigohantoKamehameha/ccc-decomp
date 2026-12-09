struct V { float x, y, z; };
struct O { char p[0x108]; struct V pos; };
struct O *func_089566C4(int, int);
void func_0895A310(int key, struct V *v){ struct O *o = func_089566C4(key, 1); if (o) o->pos = *v; }
