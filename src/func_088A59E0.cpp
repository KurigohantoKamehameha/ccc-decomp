typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" void Layout_SetPartColor(Layout *, int, Color);

struct Menu {
    char pad[0x50];
    Layout icons;
    char pad54[0x20];
    int count;
    char gap[0x38];
    char widget[0x30];
    char list[0x160];
    Layout first;
    char gap244[0x5C];
    Layout second;
    char gap2A4[0xCB0 - 0x2A4];
    char sequence[0x14];
    struct Control { char pad[0x59]; unsigned char active; } control;
    char gapD1E[0x12];
    char label[0x90];
    const char *part;

    void tint(Color color) {
        for (int i = 0; i < count; ++i)
            Layout_SetPartColor(&icons, i, color);
    }
};

extern "C" const char *D_08A28F78;
extern "C" const char D_089BA390[1], D_089BA398[1], D_089BA3A0[1], D_089BA3A8[1];
extern "C" void func_089A3ABC(void *, Menu *);
extern "C" void func_088BA8B8(void *);
extern "C" void Layout_Update(Layout *);
extern "C" void func_08874300(void *);
extern "C" void func_0889CD98(void *, unsigned);
extern "C" void func_0889CD2C(void *, const Point *);
extern "C" void func_0889CC00(void *);
extern "C" int func_089A3C7C(void *, const char *);
extern "C" void func_088B7470(Layout *, const Point *);
extern "C" void MenuIndicator_Update(Layout *);
extern "C" void Shop_Close();
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);

extern "C" void func_088A59E0(Menu *menu)
{
    func_089A3ABC(menu->sequence, menu);
    func_088BA8B8(menu->widget);
    Layout_Update(&menu->first);
    Layout_Update(&menu->second);
    func_08874300(menu->list);
    Color label = Layout_GetPartColorNamed(&menu->second, D_08A28F78);
    func_0889CD98(menu->label, label.word);
    Point anchor(0.0f, 0.0f);
    Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, D_08A28F78), &anchor);
    func_0889CD2C(menu->label, &anchor);
    func_0889CC00(menu->label);

    Point pos(0.0f, 0.0f);
    Color color;
    color.word = 0;
    if (func_089A3C7C(menu->sequence, D_089BA390) || func_089A3C7C(menu->sequence, D_089BA398)) {
        Layout_GetPartPos(&menu->first, Layout_FindPart(&menu->first, menu->part), &pos);
        color = Layout_GetPartColorNamed(&menu->first, menu->part);
    } else if (func_089A3C7C(menu->sequence, D_089BA3A0) || func_089A3C7C(menu->sequence, D_089BA3A8)) {
        Layout_GetPartPos(&menu->second, Layout_FindPart(&menu->second, menu->part), &pos);
        pos.x -= 1.0f;
        color = Layout_GetPartColorNamed(&menu->second, menu->part);
    }
    func_088B7470(&menu->icons, &pos);
    MenuIndicator_Update(&menu->icons);
    menu->tint(color);
    Menu::Control *control = &menu->control;
    if (control->active == 1) Shop_Close();
}
