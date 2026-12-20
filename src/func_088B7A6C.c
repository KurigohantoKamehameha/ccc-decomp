typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
extern Color Layout_GetPartColor(Layout *, int);
extern void Layout_SetPartColor(Layout *, int, Color);
void func_088B7A6C(Layout *layout, int index, Color rgb)
{
    if (index >= 0) {
        Color color = Layout_GetPartColor(layout, index);
        color.rgba[0] = rgb.rgba[0];
        color.rgba[1] = rgb.rgba[1];
        color.rgba[2] = rgb.rgba[2];
        Layout_SetPartColor(layout, index, color);
    }
}
