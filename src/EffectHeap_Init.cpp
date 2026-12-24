extern "C" {
extern char *D_08AF08A8;
extern int D_08A2A3B4;
extern char *g_EffectHeap;

typedef struct Arena {
    void *self;
    int size;
    int magic;
} Arena;

void *memset(void *, int, unsigned int);

void EffectHeap_Init(char *buf, int size)
{
    Arena *a;
    D_08AF08A8 = buf;
    D_08A2A3B4 = size;
    memset(D_08AF08A8, 0, D_08A2A3B4);
    a = (Arena *)D_08AF08A8;
    size = D_08A2A3B4;
    g_EffectHeap = (char *)a;
    a->size = size;
    a->self = a;
    a->magic = 0xBCBCBCBC;
}
}
