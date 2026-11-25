/* 0x088FDE48 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Reads entry i (third argument) of the table D_08A29930. */
extern "C" int D_08A29930[];
extern "C" int func_088FDE48(void* a, int b, int i){ return D_08A29930[i]; }
