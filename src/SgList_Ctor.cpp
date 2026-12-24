#include "game/sg_entry_funcs.h"
struct GalleryList;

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

extern "C" void __vec_new(void *, int, int, void (*)(void *));
extern "C" char D_2580001[];

extern "C" GalleryList *SgList_Ctor(void *s)
{
    __vec_new((S *)s, 9, 0x10, (void (*)(void *))SgEntry_Ctor);
    ((S *)s)->fFC = 0;
    for (int i = 0; i < 9; i++) {
        ((S *)s)->f90[i] = 9;
        ((S *)s)->fB4[i] = 0xC;
        ((S *)s)->fD8[i] = D_2580001;
    }
    return (GalleryList *)((S *)s);
}
