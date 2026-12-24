#include "game/sg.h"

extern "C" {
void Sg_GetServantImage(Sg *);
void IntRing_Clear(void *);
void PtrList_NewOrFail(void *, int);
void IntRing_Set(void *, int *, int);
}
extern "C" void Sg_BuildRings(Sg *s)
{
    int n, k;
    Sg_GetServantImage(s);
    IntRing_Clear(((char *)&s->rings));
    PtrList_NewOrFail(((char *)&s->rings), 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; IntRing_Set(((char *)&s->rings), &id, i); }
    n = s->entryCount;
    k = 0;
    for (int i = 0; i < n; i++) {
        int id = s->entryImages[i];
        if (id == 0x2580018) {
            IntRing_Set(((char *)&s->rings), &id, 0);
        } else {
            IntRing_Set(((char *)&s->rings), &id, 8 - k);
            k++;
        }
    }
    IntRing_Clear(((char *)&s->rings[1]));
    PtrList_NewOrFail(((char *)&s->rings[1]), 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; IntRing_Set(((char *)&s->rings[1]), &id, i); }
    int n2 = s->entryCount;
    int k2 = 0;
    for (int i = 0; i < n2; i++) {
        int id = s->entryImages[i];
        IntRing_Set(((char *)&s->rings[1]), &id, 8 - k2);
        k2++;
    }
}
