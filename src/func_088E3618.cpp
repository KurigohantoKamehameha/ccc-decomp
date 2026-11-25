/* 0x088E3618 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Command: sceGuTexProjMapMode(arg); returns the next command. */
extern "C" {
void sceGuTexProjMapMode(int);
int* func_088E3618(int* p){ sceGuTexProjMapMode(p[1]); return p + 2; }
}
