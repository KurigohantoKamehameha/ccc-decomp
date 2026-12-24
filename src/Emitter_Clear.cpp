#ifdef __cplusplus
extern "C" {
#endif
void ParticleList_Init(void *);
int sceVfpuMemset(void *, int, int);

void Emitter_Clear(void *arg0)
{
    sceVfpuMemset(arg0, 0, 0xFC);
    (*(short *)((char *)arg0 + 0xD8)) = -1;
    (*(short *)((char *)arg0 + 0xDA)) = -1;
    (*(int *)((char *)arg0 + 0xAC)) = 2;
    (*(int *)((char *)arg0 + 0xF4)) = 1;
    (*(int *)((char *)arg0 + 0xF8)) = 1;
    ParticleList_Init(((void *)((signed char *)arg0 + 0xE0)));
}

#ifdef __cplusplus
}
#endif
