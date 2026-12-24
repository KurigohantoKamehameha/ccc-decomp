struct E {
    char pad[0x10];
};

struct S {
    E e[9];
    int f90[9];
    int fB4[9];
    void *fD8[9];
    int fFC;
};

extern "C" void SgEntry_Ctor(void *);
extern "C" void __vec_new(void *, int, int, void (*)(void *));
extern "C" char D_2580001[];

extern "C" S *SgList_Ctor(S *s)
{
    __vec_new(s, 9, 0x10, SgEntry_Ctor);
    s->fFC = 0;
    for (int i = 0; i < 9; i++) {
        s->f90[i] = 9;
        s->fB4[i] = 0xC;
        s->fD8[i] = D_2580001;
    }
    return s;
}
