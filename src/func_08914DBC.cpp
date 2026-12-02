struct T { char pad[0x2C8]; void *vt; };
extern "C" char D_08A2D168[1];
extern "C" void Mem_Free(void *);
extern "C" void func_08914DBC(struct T *t, int f){ if (t) { t->vt = D_08A2D168; if (f & 1) Mem_Free(t); } }
