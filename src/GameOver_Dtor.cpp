struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C6A8[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void FileBuf_Release(void *);
extern "C" void func_08873DCC(void *, int);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void GameOver_Dtor(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C6A8; FileBuf_Release(((char *)t + 0x1A0)); FileBuf_Dtor(((char *)t + 0x1A0), 2); func_08873DCC(((char *)t + 0x70), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
