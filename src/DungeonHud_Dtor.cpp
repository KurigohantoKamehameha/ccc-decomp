struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CCB0[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void func_08873DCC(void *, int);
extern "C" void func_088C5C08(void *);
extern "C" void List_Release(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);
extern "C" void DungeonHud_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CCB0; FileBuf_Release(((char *)t + 0x164)); func_088C5C08(((char *)t + 0x150)); func_08873DCC(((char *)t + 0x14C0), 2); FileBuf_Dtor(((char *)t + 0x164), 2); __vec_delete(((char *)t + 0x60), 3, 0x50, Surface_Dtor, 0, 0); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
