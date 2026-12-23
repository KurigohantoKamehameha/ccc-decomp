extern "C" {
extern char* D_08A2975C; extern char D_08B67270[]; extern const char D_089BE0B0[]; void Heap_InitBlock(char*, void*, const char*, int, int);
void Edram_InitHeap(void){ Heap_InitBlock(D_08A2975C, D_08B67270, D_089BE0B0, 0xE0000, 0); }
}
