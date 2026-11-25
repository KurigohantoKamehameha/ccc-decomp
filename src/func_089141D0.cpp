/* 0x089141D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Runs the OSK result handler when the dialog has finished with a result. */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
static inline unsigned char Ready(M* m){ return m->b0 && m->b1; }
extern "C" void func_08914F28(M*);
extern "C" void func_089141D0(W* w){ if (w->b314 && Ready(&w->m48)) func_08914F28(&w->m48); }
