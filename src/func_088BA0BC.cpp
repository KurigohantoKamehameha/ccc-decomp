extern "C" {

struct S4 { int v; };
struct O { int f0; void *f4; };
int func_088B9E00(O *, int);
void Mob_SetPartColor(void *, int, S4);
void func_088BA0BC(O *o, int id, S4 v){ int i = func_088B9E00(o, id); if (i >= 0 && o) Mob_SetPartColor(o->f4, i, v); }

}
