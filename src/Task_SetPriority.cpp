struct Task;
extern "C" {

void Task_UpdatePriorityMask(Task *task, int id, bool on);

void Task_SetPriority(Task *task, int arg1)
{
    int var_a1;
    int var_s3;
    Task *temp_s1;
    void *var_s2;
    task = task;
    var_a1 = 0;
    temp_s1 = task;
    do {
        *((int *)(((signed char *)task) + 0x28)) = arg1;
        var_a1 += 1;
        task = (Task *)(void *)(((signed char *)task) + 8);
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
