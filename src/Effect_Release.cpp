#ifdef __cplusplus
extern "C" {
#endif
int EffectHandle_Free(int);
int EffectPack_ReleaseIfUnused(void *);
int EffectRef_Clear(void *);
int Effect_FreeTracks(void *);

void Effect_Release(void *arg0)
{
    unsigned short temp_a0;
    void *temp_s1;

    EffectHandle_Free((*(int *)((char *)arg0 + 0x100)));
    (*(int *)((char *)arg0 + 0x100)) = 0;
    EffectHandle_Free((*(int *)((char *)arg0 + 0xFC)));
    (*(int *)((char *)arg0 + 0xFC)) = 0;
    EffectHandle_Free((*(int *)((char *)arg0 + 0xF8)));
    (*(int *)((char *)arg0 + 0xF8)) = 0;
    if ((*(int *)((char *)arg0 + 0)) != 0) {
        temp_s1 = (*(void **)((char *)arg0 + 8));
        if ((int)(*(unsigned char *)((char *)arg0 + 0xD2)) > 0) {
            Effect_FreeTracks(arg0);
        }
        temp_a0 = (*(unsigned short *)((char *)temp_s1 + 0x1C));
        if ((int)temp_a0 > 0) {
            (*(unsigned short *)((char *)temp_s1 + 0x1C)) = (unsigned short)(temp_a0 - 1);
        }
        EffectPack_ReleaseIfUnused(temp_s1);
        EffectRef_Clear(arg0);
    }
}

#ifdef __cplusplus
}
#endif
