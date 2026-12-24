struct T {
    float x, y;
    int a, b;
};

extern "C" void ScrollBar_SetPos(struct T *d, const struct T *s)
{
    *d = *s;
}
