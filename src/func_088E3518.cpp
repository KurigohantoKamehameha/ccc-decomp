extern "C" {
extern char D_08B67270[]; extern char D_FFFFF[]; void* Heap_NewOrFail(void*, unsigned int, int, int, const char*, int);
void* func_088E3518(unsigned int size, const char* file, int line){ return Heap_NewOrFail(D_08B67270, size, (int)D_FFFFF, 0x10, file, line); }
}
