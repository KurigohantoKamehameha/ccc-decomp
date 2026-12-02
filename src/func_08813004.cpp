struct T { char pad[0]; void *vt; };
extern "C" char D_08A2D488[1];
extern "C" void Mem_Free(void *);
extern "C" void func_08813004(struct T *t, int f){ if (t) { t->vt = D_08A2D488; if (f & 1) Mem_Free(t); } }
