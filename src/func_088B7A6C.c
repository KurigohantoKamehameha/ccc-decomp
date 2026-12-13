typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
extern Color func_088B796C(Layout *, int);
extern void func_088B79F0(Layout *, int, Color);
void func_088B7A6C(Layout *layout, int index, Color rgb)
{
    if (index >= 0) {
        Color color = func_088B796C(layout, index);
        color.rgba[0] = rgb.rgba[0];
        color.rgba[1] = rgb.rgba[1];
        color.rgba[2] = rgb.rgba[2];
        func_088B79F0(layout, index, color);
    }
}
