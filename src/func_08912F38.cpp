/* 0x08912F38 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Full sound reset: stops all, then releases every registered cue (0xF1). */
struct SO { char pad[0xA4]; int ids[0xF1]; };
extern "C" void func_08912F08(SO*);
extern "C" void func_08911DD8(SO*, int);
extern "C" int func_08912F38(SO* o){ int r = 1; int i; func_08912F08(o); for (i = 0; i < 0xF1; i++) { if (o->ids[i] != -1) func_08911DD8(o, i); } return r; }
