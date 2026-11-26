/* 0x08974394 — matches Sony psp-gcc 1.7.1 (GCC 3.3.3) -O2 -G0. */
struct E { unsigned int id; int v; }; extern int D_08AF0F74; extern struct E* D_08AF0F70;
struct E* func_08974394(unsigned int id){ int lo, hi, mid; struct E* t = D_08AF0F70; struct E* e; hi = D_08AF0F74 - 1; lo = 0; if (id == 0) return 0; while (lo <= hi) { mid = (lo + hi) / 2; e = &t[mid]; if (e->id == id) return e; if (e->id < id) lo = mid + 1; else hi = mid - 1; } return 0; }
