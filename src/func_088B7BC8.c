typedef union {
    unsigned int word;
    unsigned char rgba[4];
} Color;

typedef struct {
    void *handle;
} Layout;

extern Color func_088B796C(Layout *, int);
extern void func_088B79F0(Layout *, int, Color);

void func_088B7BC8(Layout *layout, int index, Color opacity)
{
    if (layout->handle) {
        Color color = func_088B796C(layout, index);
        float target = opacity.rgba[3];
        float current = color.rgba[3];
        current /= 255.0f;
        target /= 255.0f;
        color.rgba[3] = (unsigned char)(int)(current * target * 255.0f);
        func_088B79F0(layout, index, color);
    }
}
