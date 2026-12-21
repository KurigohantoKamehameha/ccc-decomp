struct V { float x, y; int z, w; };
struct S { char p[0x10]; V v; char q[8]; int f28, f2C; };
extern "C" void func_08878E3C(S *, int);
extern "C" void func_08878E78(S *, float);
extern "C" void func_08878E44(S *, void *);
extern "C" void func_08878D84(S *s, const V *v, void *src, int a, int b, int c, float f)
{
    func_08878E3C(s, a);
    func_08878E78(s, f);
    func_08878E44(s, src);
    s->v = *v;
    s->f28 = b;
    s->f2C = c;
}
