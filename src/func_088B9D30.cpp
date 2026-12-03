extern "C" {

struct S { int f0; void *f4; };
void func_088E4AC0(void *, float, float, int);
void func_088B9D30(S *o, float x, float y){ if (o && o->f4) func_088E4AC0(o->f4, x, y, 0); }

}
