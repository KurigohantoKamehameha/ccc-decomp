/* 0x0890D900 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resolves a status code: passes it through, or asks the hook D_08A29A08 (default 3) when it is -1. */
typedef int (*Fn)(int);
extern "C" Fn D_08A29A08;
extern "C" int func_0890D900(int a, int b){ if (a == -1) { a = 3; if (D_08A29A08) a = D_08A29A08(b); } return a; }
