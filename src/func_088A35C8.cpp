struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CA58[1];
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void List_Release(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void func_088B94F8(void);
extern "C" void Mem_Free(void *);
extern "C" void func_088A35C8(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CA58; Layout_Release(((char *)t + 0x50)); LayoutRes_Unload(0x21); __vec_delete(((char *)t + 0xB0), 3, 0x50, func_088B94F8, 0, 0); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
