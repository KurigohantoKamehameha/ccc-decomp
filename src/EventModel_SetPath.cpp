#ifdef __cplusplus
extern "C" {
#endif
int memcpy(int, int, int);
int strlen(int);

void EventModel_SetPath(void *arg0, int arg1)
{
    memcpy((int)(void *)((signed char *)arg0 + 0x6C), arg1, strlen(arg1));
    (*(int *)((char *)arg0 + 0x4C)) = 1;
}

#ifdef __cplusplus
}
#endif
