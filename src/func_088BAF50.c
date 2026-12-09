extern char g_Pad[1];
extern int func_0890E9E8(void *, int);
extern void Se_Play(int);
int func_088BAF50(int *position, int max, int min)
{
    int result = 0;
    int old = *position;
    int next = func_0890E9E8(g_Pad, 4);
    int prev = func_0890E9E8(g_Pad, 2);
    if (next) {
        ++*position;
        if (*position > max)
            *position = min;
        result = 2;
        if (*(volatile int *)position != old)
            Se_Play(2);
    } else if (prev) {
        --*position;
        if (*position < 0)
            *position = max;
        result = 1;
        if (*(volatile int *)position != old)
            Se_Play(2);
    }
    return result;
}
