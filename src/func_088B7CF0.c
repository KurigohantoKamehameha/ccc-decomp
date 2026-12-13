typedef union {
    unsigned int word;
    unsigned char channels[4];
} Color;

typedef struct Layout Layout;
typedef struct {
    char pad[0x1C];
    Color color;
} Part;

extern int func_088B7680(Layout *, int, unsigned int);
extern Part *func_088B88CC(Layout *, int);
extern unsigned int D_08A29354;

Color func_088B7CF0(Layout *layout, int index)
{
    Color color = {0};
    if (!func_088B7680(layout, index, D_08A29354)) {
        return color;
    }
    Part *part = func_088B88CC(layout, index);
    if (!part) {
        return color;
    }
    color = part->color;
    return color;
}
