extern "C" {
void *Heap_Get(int);
void Heap_FreeOrFail(void *, void *);
void Mem_Free(void *);
int SeVoice_EndThread(void);
int func_0899ADCC(void);
extern void *g_SeVoices;
extern void *g_SeVoiceBuffers[2];
}

struct Holder {
    int i;

    Holder(int k) { i = k; }
};

extern "C" int SeVoice_Shutdown(void)
{
    int a = SeVoice_EndThread();
    if (a < 0)
        return a;
    int b = func_0899ADCC();
    if (b < 0)
        return b;
    void **p = g_SeVoiceBuffers;
    if (g_SeVoices) {
        Mem_Free(g_SeVoices);
        g_SeVoices = 0;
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
