typedef struct __attribute__((aligned(16))) {
    float x;
    float y;
} Position;

typedef struct {
    char pad00[0x40];
    Position offset;
    char pad50[0x10];
} Layout;

extern int rand(void);
extern void Layout_PlayMotion(Layout *, int, unsigned char, unsigned char);
extern void func_088B67B0(Layout *, int, int, int, unsigned char, unsigned char);
extern void func_088B8848(Layout *, unsigned int);

void func_0888CA24(Layout *widgets)
{
    int index = 0;
    Layout *widget = &widgets[index];
    do {
        func_088B67B0(widget, 0x40B, 0x40B, 0x137, 0, 0);
        Layout_PlayMotion(widget, 0, 1, 0);
        func_088B8848(widget, 8);
        Position position;
        position.x = (float)(rand() & -2048) * 2.2305175662041e-07f;
        position.y = (float)(rand() & -2048) * 1.1129304766655e-07f;
        widget->offset = position;
        ++index;
        ++widget;
    } while (index < 3);
}
