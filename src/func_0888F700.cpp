typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Label { int count; char value[12]; char name[12]; char text[12]; };
struct Menu { char pad[0x60]; Layout layout; char pad2[0x2BC - 0x64]; Label label; };
extern "C" const char *D_08A28C60;
extern "C" float D_08B64FA0;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Point *, const char *, Color, int, unsigned int);
extern "C" void func_0888F700(Menu *menu)
{
    Label *label = &menu->label;
    Color color = Layout_GetPartColorNamed(&menu->layout, D_08A28C60);
    const char *name = label->name;
    if (name) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, D_08A28C60), &pos);
        pos.y += D_08B64FA0;
        Point size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, name, color, 0, 3);
    }
    const char *value = label->value;
    if (value) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, D_08A28C60), &pos);
        pos.x += 80.0f;
        pos.y += D_08B64FA0;
        Point size(18.0f, 18.0f);
        Layout_DrawText(&menu->layout, &pos, &size, value, color, 0, 3);
    }
}
