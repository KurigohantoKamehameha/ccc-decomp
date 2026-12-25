#include "game/tex_data_funcs.h"
#include "game/palette_funcs.h"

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
}
#define R(p) (p) = (p) ? (p) + (int)&(p) : 0

void TexData_Relocate(void *texData)
{
    B *b = 0;
    int i;
    Hdr *header;
    R(((Obj *)texData)->hdr);
    header = (Hdr *)((Obj *)texData)->hdr;
    if (header->na) {
        R(header->a);
        {
            A *a = (A *)header->a;
            for (i = 0; i < header->na; i++)
                R(a[i].rel);
        }
    }
    if (header->nb) {
        {
            header->b = header->b ? header->b + (int)&header->b : 0;
            b = (B *)header->b;
            for (i = 0; i < header->nb; i++) {
                R(b[i].rel);
                Palette_ClearKeyColor((Palette *)&b[i], 0, 0xFF, 0);
            }
        }
    }
}
