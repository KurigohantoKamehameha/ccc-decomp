struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char D_08A2C988[1];
extern "C" void Layout_Release(void *);
extern "C" void TexBank_Free(int);
extern "C" void ResTable_Remove(int);
extern "C" void LayoutRes_Unload(int);
extern "C" void Layout_Delete(void *, int);
extern "C" void List_Release(struct T *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_0889A82C(struct T *t, int f){ if (t) { t->vt = D_08A2C988; Layout_Release(t->a); TexBank_Free(0x13C); ResTable_Remove(0x417); LayoutRes_Unload(0x417); Layout_Delete(t->a, 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
