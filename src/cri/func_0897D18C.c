struct Stream { char pad00[0x28]; long long size; char pad30[0x10]; long long position; int f48; char pad4C[8]; int f54; char pad58[4]; int f5C; char pad60[10]; signed char done; };
extern int func_0897D220(int, int, int, int);

int func_0897D18C(struct Stream *stream)
{
    long long left;
    int *a = &stream->f54, *b = &stream->f48, *c;
    if (stream->done != 0)
        return *a;
    c = &stream->f5C;
    left = stream->size - stream->position;
    left = left < 0x7FFFFFFF ? left : 0x7FFFFFFF;
    return func_0897D220(*a, *b, *c, left);
}
