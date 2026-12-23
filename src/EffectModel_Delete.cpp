extern "C" char D_08A2D050[1];
struct ObjC { char pad00[8]; int f08; char pad0C[0xC]; void *f18; int f1C; };
struct Obj8 { int f00; };
struct Obj4 { int f00; int f04; };
struct Handle { int f00; struct Obj4 *f04; struct Obj8 *f08; struct ObjC *f0C; };
extern "C" {
void UvAnimData_Dtor(void *, int);
void Motion_Dtor(void *, int);
void func_088FB1C4(void *, int);
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void EffectHeap_Free(void *);
void EffectModel_Delete(struct Handle *h) {
    if (h) {
        if (h->f0C) {
            struct ObjC *c = h->f0C;
            c->f18 = D_08A2D050;
            if (c->f1C) {
                c->f1C = 0;
                c->f08 = 0;
            }
            UvAnimData_Dtor(c, 0);
            Heap_FreeOrFail(Heap_Get(3), c);
        }
        if (h->f08) {
            struct Obj8 *b = h->f08;
            if (b->f00) b->f00 = 0;
            Motion_Dtor(b, 0);
            Heap_FreeOrFail(Heap_Get(3), b);
        }
        struct Obj4 *a = h->f04;
        if (a) {
            a->f04 = 0;
            func_088FB1C4(a, 0);
            Heap_FreeOrFail(Heap_Get(3), a);
        }
        EffectHeap_Free(h);
    }
}
}
