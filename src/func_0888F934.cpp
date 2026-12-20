typedef union { unsigned int word; unsigned char rgba[4]; } Color;
extern "C" const char *func_088054B8(void *, int);
struct Layout { void *handle; };
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Label { int count; char pad[0x18]; char text[1]; };
struct Menu { char pad[0x60]; Layout layout; char pad2[0x2A4 - 0x64]; void *strings; char pad3[0x2BC - 0x2A8]; Label label; const char *text(int id) { return func_088054B8(strings, id); } };
extern "C" const char *D_08A28C68;
extern "C" float D_08B64FA0;
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Point *, const char *, Color, int, unsigned int);
extern "C" void func_0888F934(Menu *menu)
{
    Color color = Layout_GetPartColorNamed(&menu->layout, D_08A28C68);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(&menu->layout, Layout_FindPart(&menu->layout, D_08A28C68), &pos);
    pos.y += D_08B64FA0;
    Point size(19.0f, 19.0f);
    Label *label = &menu->label;
    const char *text = menu->text(label->count == 0 ? -10 : -11);
    if (text) {
        Layout_DrawText(&menu->layout, &pos, &size, text, color, 0, 3);
    }
}
