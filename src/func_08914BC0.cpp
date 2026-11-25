/* 0x08914BC0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int sceUtilityGamedataInstallGetStatus(int, int, int, int);
extern "C" int func_08914BC0(int a, int b, int c, int d){ return sceUtilityGamedataInstallGetStatus(a, b, c, d); }
