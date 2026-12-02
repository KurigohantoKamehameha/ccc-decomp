struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CCE0[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void func_088E46E4(int);
extern "C" void func_088E5754(int);
extern "C" void func_088F06EC(int);
extern "C" void func_0890F004(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_088C3EB4(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CCE0; Layout_Release(((char *)t + 0x50)); func_088F06EC(0x115); func_088E5754(0x15); func_088E46E4(0x3C); Layout_Delete(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) Mem_Free(t); } }
