struct T { char pad[0x44]; void *vt; };
extern "C" char D_08A2C8C8[1];
extern "C" void func_0890F004(struct T *, int);
extern "C" void Mem_Free(void *);
extern "C" void func_08894094(struct T *t, int f){ if (t) { t->vt = D_08A2C8C8; func_0890F004(t, 0); if (f & 1) Mem_Free(t); } }
