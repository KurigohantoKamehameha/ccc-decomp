extern "C" {
extern char D_EC000[]; extern char* D_08A2975C; void Edram_InitHeap(void); unsigned int sceGeEdramGetAddr(void);
void Edram_Init(void){ D_08A2975C = (char*)((unsigned int)D_EC000 + sceGeEdramGetAddr()); Edram_InitHeap(); }
}
