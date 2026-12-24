#include "game/layout.h"
#include "game/sg.h"
extern "C" {
struct Entry { const char *name; int x; };


extern const Entry D_089B9518[10];
extern const char s_chr_bg00_00[1];
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_GetPartImageNamed(Layout *, const char *, int *);
void PtrList_NewOrFail(IntRing *, int);
void IntRing_Set(IntRing *, int *, int);
unsigned int IntRing_GetSize(IntRing *);
void Sg_BuildRings(Sg *);
int Sg_IsAllUnlocked(Sg *);
inline int Item(Sg *s, int j) { return ((int *)&s->entryImages)[j]; }
inline int ItemC(const Sg *s, int j) { return ((int *)&s->entryImages)[j]; }
inline int &ItemR(Sg *s, int j) { return ((int *)&s->entryImages)[j]; }
inline int ItemU(Sg *s, unsigned int j) { return ((int *)&s->entryImages)[j]; }
void Sg_SetupListParts(Sg *s)
{
    const int last = 8;
    for (unsigned int i = 0; i < 10; i++) Layout_SetPartNamed(&s->layout, D_089B9518[i].name, 0x2580001);
    {
        int k = 0;
        int j = 0;
        for (unsigned int i = 0; i < 10; i++) {
            if (i == 0) continue;
            if (i == 9) continue;
            if (j < s->entryCount) {
                int q = j; int v = ((int *)&s->entryImages)[q];
                if (v != 0x2580018) {
                    Layout_SetPartNamed(&s->layout, D_089B9518[last - k].name, v);
                    k++;
                }
                j++;
            }
        }
    }
    PtrList_NewOrFail(&s->rings[2], 10);
    for (unsigned int i = 0; i < 10; i++) {
        int v = -1;
        Layout_GetPartImageNamed(&s->layout, D_089B9518[i].name, &v);
        IntRing_Set(&s->rings[2], &v, i);
    }
    PtrList_NewOrFail(&s->rings[3], 9);
    for (unsigned int i = 0; i < IntRing_GetSize(&s->rings[3]); i++) {
        int v = 9;
        IntRing_Set(&s->rings[3], &v, i);
    }
    int n = s->entryCount;
    for (int i = 0; i < n; i++) {
        int v = s->entryIds[i];
        IntRing_Set(&s->rings[3], &v, last - i);
    }
    Sg_BuildRings(s);
    if (Sg_IsAllUnlocked(s)) Layout_SetPartNamed(&s->layout, s_chr_bg00_00, 0x258000C);
}
}
