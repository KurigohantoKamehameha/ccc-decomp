/* 0x088E3224 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Store and upload the projection matrix (copy kept at D_08AAF100). */
extern "C" {
extern float D_08AAF100[16]; void func_089999D4(void*, const void*, int); void sceGuSetMatrix(int, const float*);
void func_088E3224(const float* m){ func_089999D4(D_08AAF100, m, 0x40); sceGuSetMatrix(0, m); }
}
