#include "game/info_matrix_funcs.h"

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

int InfoMatrix_GetCurrentText(void *sArg)
{
    S *s = (S *)sArg;
    if (s->viewMode == 1) {
        T *t = &s->t;
        return (int)InfoMatrix_GetText((InfoMatrix *)s, t->chara, s->tab, t->slot);
    }
    return 0;
}
