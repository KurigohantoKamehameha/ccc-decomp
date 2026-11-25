/* 0x088E3204 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Upload a model matrix (GU_MODEL=2). */
extern "C" {
void sceGuSetMatrix(int, const float*);
void func_088E3204(const float* m){ sceGuSetMatrix(2, m); }
}
