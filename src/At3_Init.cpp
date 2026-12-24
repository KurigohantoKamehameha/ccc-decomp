extern "C" {
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
extern const char D_089BE830[1];
extern void *g_At3StreamBuffers[2], *g_At3OutputBuffers[2];
extern int g_At3Volumes[2], g_At3Positions[2], g_At3States[2];
extern char g_At3Playing[2], g_At3Stopping[2];
}

inline void *New(unsigned size, int align)
{
    unsigned n = size;
    return Heap_NewOrFail(Heap_Get(0), n, 2, align, D_089BE830, 0x9D);
}

extern "C" int At3_Init(void)
{
    for (int i = 0; i < 2; i++) {
        g_At3StreamBuffers[i] = New(0x20002, 0x40);
        g_At3OutputBuffers[i] = New(0x8038, 0x10);
    }
    for (int k = 0; k < 2; k++) {
        g_At3Playing[k] = 0;
        g_At3Stopping[k] = 0;
        g_At3Volumes[k] = 0;
        g_At3Positions[k] = 0;
        g_At3States[k] = 0;
    }
    return 0;
}
