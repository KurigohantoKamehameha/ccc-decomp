extern "C" {
extern float D_08AAF140[16]; void memcpy_fast(void*, const void*, int); void sceGuSetMatrix(int, const float*);
void func_088E3264(const float* m){ memcpy_fast(D_08AAF140, m, 0x40); sceGuSetMatrix(1, m); }
}
