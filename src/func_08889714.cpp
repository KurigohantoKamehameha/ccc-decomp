struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char D_08A2C798[1];
extern "C" void Surface_Dtor(void *, int);
extern "C" void List_Release(struct T *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_08889714(struct T *t, int f){ if (t) { t->vt = D_08A2C798; Surface_Dtor(t->a, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
