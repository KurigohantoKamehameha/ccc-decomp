struct Task;
extern "C" {

void Task_UpdatePriorityMask(Task *task, int id, int on);

void Task_SetPriority(Task *task, int priority)
{
    int i;
    int var_s3;
    Task *root;
    void *cursor;
    task = task;
    i = 0;
    root = task;
    do {
        *((int *)(((signed char *)task) + 0x28)) = priority;
        i += 1;
        task = (Task *)(void *)(((signed char *)task) + 8);
    } while (i < 2);
    var_s3 = 0;
    cursor = root;
    do {
        Task_UpdatePriorityMask(
            root, priority, ((*((unsigned char *)(((signed char *)cursor) + 0x15))) | (priority == var_s3)) != 0);
        var_s3 += 1;
        cursor = (void *)(((signed char *)cursor) + 2);
        if (!cursor) {
        }
    } while (var_s3 < 8);
}
}
