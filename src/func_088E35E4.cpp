extern "C" {
void sceGuTexMapMode(int, int, int);
int* func_088E35E4(int* p){ sceGuTexMapMode(p[1], p[2], p[3]); return p + 4; }
}
