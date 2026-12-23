struct S { char p[0x3678]; int ids[9]; int count; char list[0x10], list2[0x10]; };
extern "C" {
void Sg_GetServantImage(S *);
void IntRing_Clear(void *);
void PtrList_NewOrFail(void *, int);
void IntRing_Set(void *, int *, int);
}
extern "C" void Sg_BuildRings(S *s)
{
    int n, k;
    Sg_GetServantImage(s);
    IntRing_Clear(s->list);
    PtrList_NewOrFail(s->list, 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; IntRing_Set(s->list, &id, i); }
    n = s->count;
    k = 0;
    for (int i = 0; i < n; i++) {
        int id = s->ids[i];
        if (id == 0x2580018) {
            IntRing_Set(s->list, &id, 0);
        } else {
            IntRing_Set(s->list, &id, 8 - k);
            k++;
        }
    }
    IntRing_Clear(s->list2);
    PtrList_NewOrFail(s->list2, 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; IntRing_Set(s->list2, &id, i); }
    int n2 = s->count;
    int k2 = 0;
    for (int i = 0; i < n2; i++) {
        int id = s->ids[i];
        IntRing_Set(s->list2, &id, 8 - k2);
        k2++;
    }
}
