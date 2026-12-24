#include "game/material_anim_funcs.h"
#include "game/tex_data_funcs.h"

extern "C" {
typedef struct A {
    char pad[0x28];
    int ref;
    int pad1;
} A;

typedef struct B {
    char pad[0x30];
} B;

typedef struct H {
    int na;
    int nb;
    int pad;
    unsigned int flags;
    int b;
    int a;
} H;

#define FIX(f) ((f) = (f) ? (f) + (int)&(f) : 0)

void MaterialAnim_Relocate(MaterialAnim *ppArg)
{
    H **pp = (H **)ppArg;
    if (!((*pp)->flags & 1)) {
        B *b;
        A *a;
        int i;
        FIX((*pp)->b);
        FIX((*pp)->a);
        b = (B *)(*pp)->b;
        a = (A *)(*pp)->a;
        for (i = 0; i < (*pp)->na; i++)
            FIX(a[i].ref);
        for (i = 0; i < (*pp)->nb; i++)
            TexData_Relocate(&b[i]);
        (*pp)->flags |= 1;
    }
}
}
