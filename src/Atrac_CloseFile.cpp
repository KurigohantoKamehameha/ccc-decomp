#include "game/atrac_funcs.h"
#include "game/file_funcs.h"

struct S {
    char pad[0x34];
    void *binder;
    int memFile;
};

extern "C" void func_0897AC98(void *);

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

void Atrac_CloseFile(Atrac *atrac)
{
    S *s = (S *)atrac;
    if (!s->memFile) {
        R<S> r(s);
        File_WaitClose((int)r.p->binder);
        func_0897AC98(r.p->binder);
    }
}
