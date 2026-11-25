/* 0x088E35E4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Command: sceGuTexMapMode(args); returns the next command. */
extern "C" {
void sceGuTexMapMode(int, int, int);
int* func_088E35E4(int* p){ sceGuTexMapMode(p[1], p[2], p[3]); return p + 4; }
}
