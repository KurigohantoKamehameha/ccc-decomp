/* 0x088E3264 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Store and upload the view matrix (copy at D_08AAF140). */
extern "C" {
extern float D_08AAF140[16]; void memcpy_fast(void*, const void*, int); void sceGuSetMatrix(int, const float*);
void func_088E3264(const float* m){ memcpy_fast(D_08AAF140, m, 0x40); sceGuSetMatrix(1, m); }
}
