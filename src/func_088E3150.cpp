/* 0x088E3150 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Starts the libgu display list (0x80000-byte list at D_08A2E900). */
extern "C" {
extern char D_08A2E900[]; void func_08995C68(int, void*, int);
void func_088E3150(void){ func_08995C68(0, D_08A2E900, 0x80000); }
}
