typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct Handle { int f0; void *mob; } Handle;
typedef struct Layout { Handle *handle; int f4; int part; } Layout;
extern Color func_088E523C(void *, int);
Color func_088B796C(Layout *layout, int index)
{
    Handle *h = layout->handle;
    if (h && index >= 0 && layout->part >= 0) {
        return func_088E523C(h->mob, index);
    }
    {
        Color c;
        c.word = 0;
        return c;
    }
}
