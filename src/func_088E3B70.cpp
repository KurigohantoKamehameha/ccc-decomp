/* 0x088E3B70 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Constructor of a 0x41C-byte animation object (256-word table, speed 0.1). */
struct Node { char pad[0xC]; Node* fC; };
struct Obj { int w[256]; int f400; Node* f404; int f408; Node* f40C; unsigned char b410, b411, b412, b413; float f414; float f418; };
extern "C" Obj* func_088E3B70(Obj* o){ int i; o->f400 = -1; o->f404 = 0; o->f408 = 0; o->f40C = 0; o->b410 = 1; o->b411 = 1; o->b412 = 0; o->b413 = 0xF; o->f418 = 0.1f; o->f414 = 0.0f; for (i = 0; i < 256; i++) o->w[i] = 0; return o; }
