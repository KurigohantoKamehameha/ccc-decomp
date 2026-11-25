/* 0x088E8AFC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Queues 2D command type 0xE with one argument. */
struct Cmd { int type; Cmd* next; int f8; };
extern "C" Cmd* func_088E73C4(int);
extern "C" int func_088E7448(Cmd*, int, int);
extern "C" int func_088E8AFC(int v, int layer, int pri){ Cmd* c = func_088E73C4(0xC); if (!c) return 0; func_088E7448(c, layer, pri); c->type = 0xE; c->f8 = v; return 1; }
