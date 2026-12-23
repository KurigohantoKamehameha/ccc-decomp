extern "C" {
extern char D_08B67270[]; int Heap_GetFreeSize(void*);
int Edram_GetFreeSize(void){ return Heap_GetFreeSize(D_08B67270); }
}
