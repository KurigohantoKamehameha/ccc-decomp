/* 0x088E59CC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Frees an object and the buffers it owns (+0x1C, and +8 unless flag 0x10 says it is borrowed). */
struct O { int flags; int f4; void* f8; int pad[4]; void* f1C; };
extern "C" void func_088E1B68(void*);
extern "C" void func_088E1B34(void*);
extern "C" void func_088E59CC(O* o){ if (o) { if (o->f1C) func_088E1B68(o->f1C); if (!(o->flags & 0x10) && o->f8) func_088E1B68(o->f8); func_088E1B34(o); } }
