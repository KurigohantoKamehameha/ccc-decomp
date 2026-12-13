struct S { short a; short b; int c; };
struct O { char p[0x20]; S *arr; int n; };
extern "C" S *func_088B8A60(O *o)
{
    if (!o->arr) return 0;
    for (int i = 0; i < o->n; i++) {
        S *e = &o->arr[i];
        if (e->b < 0 && e->a < 0 && e->c == -1) return e;
    }
    return 0;
}
