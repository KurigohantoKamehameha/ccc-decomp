#ifdef __cplusplus
extern "C" {
#endif
float Random_FloatHalf();

void *Random_VecHalf(void *arg0)
{
    (*(float *)((char *)arg0 + 0)) = Random_FloatHalf();
    (*(float *)((char *)arg0 + 4)) = Random_FloatHalf();
    (*(float *)((char *)arg0 + 8)) = Random_FloatHalf();
    return arg0;
}

#ifdef __cplusplus
}
#endif
