extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void Mem_Free(void *);
int SeVoice_EndThread(void);
int func_0899ADCC(void);
extern void *D_08A29A98;
extern void *D_08A29A90[2];
}
struct Holder {
    int i;
    Holder(int k) { i = k; }
};
extern "C" int SeVoice_Shutdown(void)
{
    int a = SeVoice_EndThread();
    if (a < 0) return a;
    int b = func_0899ADCC();
    if (b < 0) return b;
    void **p = D_08A29A90;
    if (D_08A29A98) {
        Mem_Free(D_08A29A98);
        D_08A29A98 = 0;
    }
    int i = 0;
    do {
        if (*p) {
            Holder h(i);
            Heap_FreeOrFail(Heap_Get(0), *p);
            *p = 0;
            i = h.i;
        }
        i++;
        p++;
    } while (i < 2);
    return 0;
}
