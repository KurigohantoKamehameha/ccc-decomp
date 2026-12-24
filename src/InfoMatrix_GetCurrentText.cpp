struct T {
    int chara;
    int scroll;
    int slot;
};

struct S {
    char pad[0x1224];
    T t;
    char p[0x1304 - 0x1224 - sizeof(T)];
    int tab;
    int viewMode;
};

extern "C" int InfoMatrix_GetText(S *, int, int, int);

extern "C" int InfoMatrix_GetCurrentText(void *sArg)
{
    S *s = (S *)sArg;
    if (s->viewMode == 1) {
        T *t = &s->t;
        return InfoMatrix_GetText(s, t->chara, s->tab, t->slot);
    }
    return 0;
}
