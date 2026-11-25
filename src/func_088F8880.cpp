/* 0x088F8880 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Plays or stops a sound handle (+0x10) and sets flag 2 when it reports finished. */
struct O { unsigned int f0; int pad[3]; void* f10; };
extern "C" void func_088FB8F8(void*);
extern "C" void func_088FF220(void*);
extern "C" int func_088FD444(void*);
extern "C" void func_088F8880(O* o, int on){ if (on) func_088FB8F8(o->f10); else func_088FF220(o->f10); if (func_088FD444(o->f10)) o->f0 |= 2; }
