#define NULL 0

#ifdef __cplusplus
extern "C" {
#endif
int strcmp(void *, int);
extern int g_FileTaskList;

void *FileTask_Find(int arg0)
{
    int temp_a0;
    void *temp_s3;
    void *var_s4;

    var_s4 = (*(void **)((char *)(&g_FileTaskList) + 4));
    if (var_s4 != &g_FileTaskList) {
    loop_2:
        temp_s3 = (*(void **)((char *)var_s4 + 0));
        temp_a0 = (*(int *)((char *)temp_s3 + 0x44));
        if ((temp_a0 == 0x32) || (temp_a0 == 0x33) || (strcmp(temp_s3, arg0) != 0)) {
            var_s4 = (*(void **)((char *)var_s4 + 4));
            if (var_s4 == &g_FileTaskList) {
                return NULL;
            }
            goto loop_2;
        }
        return temp_s3;
    }
    return NULL;
}

#ifdef __cplusplus
}
#endif
