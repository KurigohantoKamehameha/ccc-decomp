/* 0x089153B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
extern "C" int sceUtilitySavedataUpdate(int);
extern "C" int func_089153B0(void){ return sceUtilitySavedataUpdate(2); }
