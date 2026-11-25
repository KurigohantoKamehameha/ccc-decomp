/* 0x088E2CD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Calls func_08996204 (libgu) and counts frames. */
extern "C" {
void func_08996204(void); extern int D_08A29758;
void func_088E2CD4(void){ func_08996204(); D_08A29758++; }
}
