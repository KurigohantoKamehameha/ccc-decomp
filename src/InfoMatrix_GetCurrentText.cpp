struct T { int f0; int f4; int f8; };
struct S { char pad[0x1224]; T t; char p[0x1304 - 0x1224 - sizeof(T)]; int tab; int viewMode; };
extern "C" int InfoMatrix_GetText(S *, int, int, int);
extern "C" int InfoMatrix_GetCurrentText(S *s)
{
    if (s->viewMode == 1) {
        T *t = &s->t;
        return InfoMatrix_GetText(s, t->f0, s->tab, t->f8);
    }
    return 0;
}
