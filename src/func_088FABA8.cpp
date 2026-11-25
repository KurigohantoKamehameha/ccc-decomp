/* 0x088FABA8 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Duration of the held animation: (frames - 1) * frame time, 0 when empty. */
struct K { float f0; float f4; };
struct R { K* f0; };
extern "C" float func_088FABA8(R* r){ K* k = r->f0; if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }
