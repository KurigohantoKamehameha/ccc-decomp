struct H { int a; int f4; };
struct O { char p[0x48]; struct H *f48; int f4C; int f50; };
int Pak_PendingCount(void); void func_088E4AC0(int, float, float, void *);
void func_088941CC(struct O *o){ if (!(o->f4C & 2)) { if (!Pak_PendingCount()) return; if (!(o->f4C & 1) && o->f50 < 150) return; } func_088E4AC0(o->f48->f4, 0.0f, 0.0f, 0); }
