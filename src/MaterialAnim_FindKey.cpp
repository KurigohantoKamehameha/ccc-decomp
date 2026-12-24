#include "game/material_key.h"
#include "game/material_anim.h"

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

void MaterialAnim_FindKey(struct MaterialAnim *o, int i, float t, struct MaterialKey **out)
{
    struct A *a = &((struct B *)o->data)->a[i];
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
