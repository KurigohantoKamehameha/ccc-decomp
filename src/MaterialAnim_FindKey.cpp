#include "game/material_key.h"
#include "game/material_anim.h"
#include "game/material_anim_funcs.h"

extern "C" {
struct A {
    char p[0x20];
    int n;
    int q;
    struct MaterialKey *k;
    char r[4];
};

struct B {
    char p[0x14];
    struct A *a;
};

void MaterialAnim_FindKey(MaterialAnim *materialAnim, int i, float t, MaterialKey **out)
{
    struct A *a = &((struct B *)materialAnim->data)->a[i];
    int j;
    struct MaterialKey *k;
    if (!a)
        return;
    k = &a->k[a->n - 1];
    j = a->n - 1;
    while (j >= 0) {
        if (k->time <= t) {
            *out = k;
            break;
        }
        j--;
        k--;
    }
}
}
