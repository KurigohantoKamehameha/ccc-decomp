extern "C" {
extern char D_08B67270[]; void Heap_FreeOrFail(void*, void*);
void Edram_Delete(void* p){ Heap_FreeOrFail(D_08B67270, p); }
}
