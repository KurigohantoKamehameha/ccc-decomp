extern "C" {

int Task_UpdatePriorityMask(void *, int, int);

void Task_SetPriority(void *arg0, int arg1)
{
    int var_a1;
    int var_s3;
    void *temp_s1;
    void *var_s2;
    arg0 = arg0;
    var_a1 = 0;
    temp_s1 = arg0;
    do {
        *((int *)(((signed char *)arg0) + 0x28)) = arg1;
        var_a1 += 1;
        arg0 = (void *)(((signed char *)arg0) + 8);
    } while (var_a1 < 2);
    var_s3 = 0;
    var_s2 = temp_s1;
    do {
        Task_UpdatePriorityMask(
            temp_s1, arg1, ((*((unsigned char *)(((signed char *)var_s2) + 0x15))) | (arg1 == var_s3)) != 0);
        var_s3 += 1;
        var_s2 = (void *)(((signed char *)var_s2) + 2);
        if (!var_s2) {
        }
    } while (var_s3 < 8);
}
}
