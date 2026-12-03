typedef struct S { short f0; short f2; } S;
extern "C" void func_088240CC(int, int);
extern "C" int func_08823EF8(int);
struct H { S *p; int v; H(S *s) { v = -1; p = s; } };
extern "C" void func_08823F58(H *, int);
extern "C" void func_08824280(int a, int b, S *s)
{
    func_088240CC(a, b);
    if (s) {
        s->f2 = a;
        H h(s);

        h.v = func_08823EF8(s->f0);
        func_08823F58(&h, 0);
    }
}
