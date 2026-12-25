#include "game/tex_data_funcs.h"

extern "C" {
typedef struct A {
    char p0[0x10];
    int rel;
    char p14[0xC];
} A;

typedef struct B {
    char p0[0xC];
    int rel;
} B;

typedef struct Hdr {
    int na, nb;
    int a, b;
} Hdr;

typedef struct Obj {
    char p0[0x20];
    int hdr;
} Obj;

void Palette_ClearKeyColor(void *, int, int, int);
}
#define R(p) (p) = (p) ? (p) + (int)&(p) : 0

void TexData_Relocate(void *o)
{
    B *b = 0;
    int i;
    Hdr *h;
    R(((Obj *)o)->hdr);
    h = (Hdr *)((Obj *)o)->hdr;
    if (h->na) {
        R(h->a);
        {
            A *a = (A *)h->a;
            for (i = 0; i < h->na; i++)
                R(a[i].rel);
        }
    }
    if (h->nb) {
        {
            h->b = h->b ? h->b + (int)&h->b : 0;
            b = (B *)h->b;
            for (i = 0; i < h->nb; i++) {
                R(b[i].rel);
                Palette_ClearKeyColor(&b[i], 0, 0xFF, 0);
            }
        }
    }
}
