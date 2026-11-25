/* 0x0890E4F0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Power callback trampoline: forwards to the hook D_08A29A24. */
typedef void (*Fn)(int, int, void*);
extern "C" Fn D_08A29A24;
extern "C" int func_0890E4F0(int a, int b, void* c){ if (D_08A29A24) D_08A29A24(a, b, c); return 0; }
