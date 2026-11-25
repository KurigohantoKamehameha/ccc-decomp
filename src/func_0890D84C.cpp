/* 0x0890D84C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Result of a finished async read (status 2), -1 otherwise. */
extern "C" void func_0897C300(int, int*);
extern "C" void func_0897C370(int, long long*);
extern "C" int func_0890D84C(int x){ long long v; int st; func_0897C300(x, &st); if (st == 2) { func_0897C370(x, &v); return (int)v; } return -1; }
