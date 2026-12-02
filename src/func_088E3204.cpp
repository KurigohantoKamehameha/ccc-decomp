extern "C" {
void sceGuSetMatrix(int, const float*);
void func_088E3204(const float* m){ sceGuSetMatrix(2, m); }
}
