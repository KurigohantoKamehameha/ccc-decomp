struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char D_08A2C988[1];
extern "C" void Layout_Release(void *);
extern "C" void func_088F06EC(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E46E4(int);
extern "C" void Layout_Delete(void *, int);
extern "C" void func_0890F004(struct T *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_0889A82C(struct T *t, int f){ if (t) { t->vt = D_08A2C988; Layout_Release(t->a); func_088F06EC(0x13C); func_088E5754(0x417); func_088E46E4(0x417); Layout_Delete(t->a, 2); func_0890F004(t, 0); if (f & 1) Mem_Free(t); } }
