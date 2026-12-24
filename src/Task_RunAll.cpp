extern "C" void Task_RunPriority(void *, void *, int);

extern "C" void Task_RunAll(void *a, void *b)
{
    int i;
    for (i = 0; i < 8; i++)
        Task_RunPriority(a, b, i);
}
