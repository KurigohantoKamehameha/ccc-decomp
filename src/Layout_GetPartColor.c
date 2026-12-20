typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct Handle { int f0; void *mob; } Handle;
typedef struct Layout { Handle *handle; int f4; int part; } Layout;
extern Color Mob_GetPartColor(void *, int);
Color Layout_GetPartColor(Layout *layout, int index)
{
    Handle *h = layout->handle;
    if (h && index >= 0 && layout->part >= 0) {
        return Mob_GetPartColor(h->mob, index);
    }
    {
        Color c;
        c.word = 0;
        return c;
    }
}
