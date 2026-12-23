extern "C" {

struct S { int f0; void *f4; };
void Mob_Draw(void *, float, float, int);
void func_088B9D30(S *o, float x, float y){ if (o && o->f4) Mob_Draw(o->f4, x, y, 0); }

}
