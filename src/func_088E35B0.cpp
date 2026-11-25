/* 0x088E35B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Resets the 2D/command buffers (D_08AAF180, D_08ABF180). */
extern "C" {
extern int D_08B64DE0; extern int D_08B672D4; extern char D_08AAF180[]; extern char D_08ABF180[]; extern char* D_08A29768; extern char* D_08A2976C;
void func_088E35B0(void){ D_08B64DE0 = 0; D_08B672D4 = 0; D_08A29768 = D_08AAF180; D_08A2976C = D_08ABF180; }
}
