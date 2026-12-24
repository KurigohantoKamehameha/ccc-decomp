extern "C" {
extern char D_EC000[];
extern char *g_EdramHeapBase;
void Edram_InitHeap(void);
unsigned int sceGeEdramGetAddr(void);

void Edram_Init(void)
{
    g_EdramHeapBase = (char *)((unsigned int)D_EC000 + sceGeEdramGetAddr());
    Edram_InitHeap();
}
}
