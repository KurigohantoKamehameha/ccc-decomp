#ifdef __cplusplus
extern "C" {
#endif
typedef struct Flags {
    unsigned int b0 : 1, b1 : 3, b4 : 1, rest : 27;
} Flags;

extern char *g_HeapsReady;
extern Flags g_EffectSystem;
char *EffectPackPool_Init(char *, int);
char *EffectTrackPool_Init(char *, int);
char *EmitterPool_Init(char *, int);
char *ParticlePool_Init(char *, int);
int Random_Init(void);
int EffectContext_Init(void);
void EffectHeap_Init(char *, int);
int EffectSystem_InitStub(void);
int EffectScreen_Init(void);

char *EffectSystem_Init(int arg0, int arg1)
{
    unsigned int limit = 0x80000;
    char *base = g_HeapsReady;
    char *p = EffectPackPool_Init(base, 0x20);
    p = EffectTrackPool_Init(p, 0x80);
    p = EmitterPool_Init(p, 0x80);
    p = ParticlePool_Init(p, 0x100);
    unsigned int used = p - base;
    char *end = p;
    unsigned int size = limit;
    if (used > limit)
        return 0;
    Random_Init();
    EffectContext_Init();
    g_EffectSystem.b0 = 1;
    g_EffectSystem.b4 = 1;
    EffectHeap_Init(end, size - used);
    EffectSystem_InitStub();
    EffectScreen_Init();
    return end;
}
#ifdef __cplusplus
}
#endif
