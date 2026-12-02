struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C898[1];
extern "C" void func_0880555C(void *);
extern "C" void func_0880559C(void *, int);
extern "C" void func_08805648(void *);
extern "C" void Layout_Delete(void *, int);
extern "C" void Layout_Release(void *);
extern "C" void LayoutRes_Unload(int);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_08893DC4(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C898; func_08805648(((char *)t + 0xB8)); Layout_Release(((char *)t + 0x50)); func_0880555C(((char *)t + 0xB0)); LayoutRes_Unload(0x4E); func_0880559C(((char *)t + 0xB8), 2); Layout_Delete(((char *)t + 0x50), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
