#ifdef __cplusplus
extern "C" {
#endif
int StringList_Get(void *arg0, int arg1)
{
    if (arg1 < (*(int *)((char *)arg0 + 0))) {
        return (*(int *)((char *)arg0 + 4)) + (arg1 * 0x44) + 4;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
