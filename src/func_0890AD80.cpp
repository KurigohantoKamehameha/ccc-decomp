/* 0x0890AD80 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Duration of the held animation: (frames - 1) * frame time. */
struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" float func_0890AD80(C* c){ K* k = c->f1C; if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }
