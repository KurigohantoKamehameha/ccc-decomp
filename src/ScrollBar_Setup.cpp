extern "C" {
int ScrollBar_GetLayer(void *);
int ScrollBar_GetPriority(void *);
void ScrollBar_SetupEx(void *, float, float, int, float, int, int, int);

void ScrollBar_Setup(void *bar, int b, int c, float x, float y, float z)
{
    int r1 = ScrollBar_GetLayer(bar);
    int r2 = ScrollBar_GetPriority(bar);
    ScrollBar_SetupEx(bar, x, y, b, z, c, r1, r2);
}
}
