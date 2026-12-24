#include "game/layout.h"

extern "C" {
struct Entry { const char *name; int x; };
struct Vec { int p[4]; };
struct S { char p[0x50]; Layout lay; char padB0[0x3580]; int f3630[18]; int f3678[9]; int n; char q[0x20]; Vec a, b; };
extern const Entry D_089B9518[10];
extern const char s_chr_bg00_00[1];
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_GetPartImageNamed(Layout *, const char *, int *);
void PtrList_NewOrFail(Vec *, int);
void IntRing_Set(Vec *, int *, int);
unsigned int IntRing_GetSize(Vec *);
void Sg_BuildRings(S *);
int Sg_IsAllUnlocked(S *);
inline int Item(S *s, int j) { return s->f3678[j]; }
inline int ItemC(const S *s, int j) { return s->f3678[j]; }
inline int &ItemR(S *s, int j) { return s->f3678[j]; }
inline int ItemU(S *s, unsigned int j) { return s->f3678[j]; }
void Sg_SetupListParts(S *s)
{
    const int last = 8;
    for (unsigned int i = 0; i < 10; i++) Layout_SetPartNamed(&s->lay, D_089B9518[i].name, 0x2580001);
    {
        int k = 0;
        int j = 0;
        for (unsigned int i = 0; i < 10; i++) {
            if (i == 0) continue;
            if (i == 9) continue;
            if (j < s->n) {
                int q = j; int v = s->f3678[q];
                if (v != 0x2580018) {
                    Layout_SetPartNamed(&s->lay, D_089B9518[last - k].name, v);
                    k++;
                }
                j++;
            }
        }
    }
    PtrList_NewOrFail(&s->a, 10);
    for (unsigned int i = 0; i < 10; i++) {
        int v = -1;
        Layout_GetPartImageNamed(&s->lay, D_089B9518[i].name, &v);
        IntRing_Set(&s->a, &v, i);
    }
    PtrList_NewOrFail(&s->b, 9);
    for (unsigned int i = 0; i < IntRing_GetSize(&s->b); i++) {
        int v = 9;
        IntRing_Set(&s->b, &v, i);
    }
    int n = s->n;
    for (int i = 0; i < n; i++) {
        int v = s->f3630[i];
        IntRing_Set(&s->b, &v, last - i);
    }
    Sg_BuildRings(s);
    if (Sg_IsAllUnlocked(s)) Layout_SetPartNamed(&s->lay, s_chr_bg00_00, 0x258000C);
}
}
