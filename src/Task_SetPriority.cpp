struct Backlog;
extern "C" {

int Task_UpdatePriorityMask(void *, int, int);

void Task_SetPriority(Backlog *backlog, int arg1)
{
    int var_a1;
    int var_s3;
    void *temp_s1;
    void *var_s2;
    backlog = backlog;
    var_a1 = 0;
    temp_s1 = backlog;
    do {
        *((int *)(((signed char *)backlog) + 0x28)) = arg1;
        var_a1 += 1;
        backlog = (Backlog *)(void *)(((signed char *)backlog) + 8);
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
