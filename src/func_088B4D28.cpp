struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CB78[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void func_088B54F0(void *);
extern "C" void List_Release(void *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_088B4D28(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CB78; func_088B54F0(t); FileBuf_Dtor(((char *)t + 0x68), 2); List_Release(t, 0); if (f & 1) Mem_Free(t); } }
