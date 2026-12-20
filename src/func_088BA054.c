typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { int f0; void *mob; } Handle;
extern int func_088B9E00(Handle *, int);
extern Color Mob_GetPartColor(void *, int);
Color func_088BA054(Handle *h, int arg)
{
    Color c;
    int idx;
    c.word = 0;
    idx = func_088B9E00(h, arg);
    if (idx < 0) return c;
    if (h) c = Mob_GetPartColor(h->mob, idx);
    return c;
}
