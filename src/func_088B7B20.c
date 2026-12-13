typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
extern Color func_088B796C(Layout *, int);
extern void func_088B79F0(Layout *, int, Color);
void func_088B7B20(Layout *layout, int index, Color opacity)
{
    if (layout->handle) {
        Color color = func_088B796C(layout, index);
        color.rgba[3] = opacity.rgba[3];
        func_088B79F0(layout, index, color);
    }
}
