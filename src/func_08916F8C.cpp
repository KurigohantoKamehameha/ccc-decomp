/* 0x08916F8C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Small function with calls or branches, drafted by tools/translate2.py (result-variable form). */
extern "C" int sceDisplayWaitVblankStart();
extern "C" int func_08916F8C(void){ int ret = 0x0; sceDisplayWaitVblankStart(); return ret; }
