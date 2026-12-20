typedef union { unsigned int word; unsigned char rgba[4]; } Color;
typedef struct { void *handle; } Layout;
extern Color Layout_GetPartColor(Layout *, int);
extern void Layout_SetPartColor(Layout *, int, Color);
void Layout_SetPartAlpha(Layout *layout, int index, Color opacity)
{
    if (layout->handle) {
        Color color = Layout_GetPartColor(layout, index);
        color.rgba[3] = opacity.rgba[3];
        Layout_SetPartColor(layout, index, color);
    }
}
