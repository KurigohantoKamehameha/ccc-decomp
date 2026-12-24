struct Emitter;
#ifdef __cplusplus
extern "C" {
#endif
void ParticleList_Init(void *);
int sceVfpuMemset(void *, int, int);

void Emitter_Clear(Emitter *emitter)
{
    sceVfpuMemset(emitter, 0, 0xFC);
    (*(short *)((char *)emitter + 0xD8)) = -1;
    (*(short *)((char *)emitter + 0xDA)) = -1;
    (*(int *)((char *)emitter + 0xAC)) = 2;
    (*(int *)((char *)emitter + 0xF4)) = 1;
    (*(int *)((char *)emitter + 0xF8)) = 1;
    ParticleList_Init(((void *)((signed char *)emitter + 0xE0)));
}

#ifdef __cplusplus
}
#endif
