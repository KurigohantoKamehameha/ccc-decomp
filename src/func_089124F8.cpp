/* 0x089124F8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Stops the sound registered under cue i (0..0xF0). */
struct O { char pad[0xA4]; int ids[0xF1]; };
extern "C" void func_089113C0(int);
extern "C" void func_089124F8(O* o, int i){ if (i < 0 || i > 0xF0) return; if (o->ids[i] == -1) return; func_089113C0(o->ids[i]); }
