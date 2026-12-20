typedef union {
    unsigned int word;
    unsigned char channels[4];
} Color;
typedef struct Layout Layout;
typedef struct {
    char pad00[0x14];
    Color startColor;
    char pad18[4];
    Color targetColor;
} Part;

extern Part *func_088B8A24(Layout *, int);
extern Color Layout_GetPartColor(Layout *, int);
extern void func_088B74E4(Layout *, int, int);
extern int D_08A29358;

void func_088B7D88(Layout *layout, int index, Color target)
{
    Part *part = func_088B8A24(layout, index);
    if (part) {
        unsigned int nextColor = target.word;
        Color previous = Layout_GetPartColor(layout, index);
        *(unsigned int *)((unsigned int)part + 0x14) = previous.word;
        *(unsigned int *)((unsigned int)part + 0x1C) = nextColor;
        func_088B74E4(layout, index, D_08A29358);
    }
}
