typedef union {
    unsigned int word;
    unsigned char rgba[4];
} Color;

typedef struct {
    void *handle;
} Layout;

extern Color Layout_GetPartColor(Layout *, int);
extern void Layout_SetPartColor(Layout *, int, Color);

void func_088B7BC8(Layout *layout, int index, Color opacity)
{
    if (layout->handle) {
        Color color = Layout_GetPartColor(layout, index);
        float target = opacity.rgba[3];
        float current = color.rgba[3];
        current /= 255.0f;
        target /= 255.0f;
        color.rgba[3] = (unsigned char)(int)(current * target * 255.0f);
        Layout_SetPartColor(layout, index, color);
    }
}
