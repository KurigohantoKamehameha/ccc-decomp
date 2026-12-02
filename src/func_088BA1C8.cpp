/* 0x088BA1C8 — matches SNC 1.2.7503.0 -O2 CPP. */
struct U { unsigned f; };
extern "C" struct U *func_088B9E60(void *, void *);
extern "C" bool func_088BA1C8(void *a, void *b, bool on){ struct U *u = func_088B9E60(a, b); if (!u) return false; if (on == true) u->f &= ~4; else u->f |= 4; return true; }

