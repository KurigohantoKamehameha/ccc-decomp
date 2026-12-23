struct S { char p[0x3678]; int ids[9]; int count; char list[0x10], list2[0x10]; };
extern "C" {
void func_0889E7E8(S *);
void func_089A32F8(void *);
void PtrList_NewOrFail(void *, int);
void func_089A3334(void *, int *, int);
}
extern "C" void func_0889E138(S *s)
{
    int n, k;
    func_0889E7E8(s);
    func_089A32F8(s->list);
    PtrList_NewOrFail(s->list, 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; func_089A3334(s->list, &id, i); }
    n = s->count;
    k = 0;
    for (int i = 0; i < n; i++) {
        int id = s->ids[i];
        if (id == 0x2580018) {
            func_089A3334(s->list, &id, 0);
        } else {
            func_089A3334(s->list, &id, 8 - k);
            k++;
        }
    }
    func_089A32F8(s->list2);
    PtrList_NewOrFail(s->list2, 9);
    for (int i = 0; i < 9; i++) { int id = 0x2580001; func_089A3334(s->list2, &id, i); }
    int n2 = s->count;
    int k2 = 0;
    for (int i = 0; i < n2; i++) {
        int id = s->ids[i];
        func_089A3334(s->list2, &id, 8 - k2);
        k2++;
    }
}
