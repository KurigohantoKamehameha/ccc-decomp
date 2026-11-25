/* 0x0889C9E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small wrapper or check, drafted from its instruction pattern (tools/autogen.py). */
extern "C" void func_088E1B34(void*);
extern "C" void func_0889C9E0(void* p, int flag){ if (p && (flag & 1)) func_088E1B34(p); }
