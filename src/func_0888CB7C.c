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
extern void Layout_Update(Layout *);
extern int Layout_IsMotionEnd(Layout *);

void func_0888CB7C(Layout *widgets)
{
    Position position;
    int index = 0;
    Layout *widget = &widgets[index];
    do {
        Layout_Update(widget);
        if (Layout_IsMotionEnd(widget) == 1) {
            float x = (float)(rand() & -2048) * 2.1420419216156006e-07f + 10.0f;
            float y = (float)(rand() & -2048) * 1.1129304766655e-07f;
            Position *point = &position;
            position.x = x;
            position.y = y;
            unsigned char loop = 0;
            widget->offset = position;
            if (!(point->y < 120.0f)) loop = 1;
            Layout_PlayMotion(widget, 0, 1, loop);
        }
        ++index;
        ++widget;
    } while (index < 3);
}
