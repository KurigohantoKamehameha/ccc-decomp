#ifdef __cplusplus
extern "C" {
#endif
void TexBank_Destroy(void *);
void ActorTextures_Release(void *arg0)
{
    if ((*(int *)((char *)arg0 + 8)) != 0) {
        TexBank_Destroy(arg0);
    }
    (*(int *)((char *)arg0 + 0x18)) = -1;
    (*(int *)((char *)arg0 + 0x14)) = -1;
    (*(int *)((char *)arg0 + 0x10)) = -1;
}

#ifdef __cplusplus
}
#endif
