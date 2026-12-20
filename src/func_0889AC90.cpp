typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" void Layout_SetPartAlpha(Layout *, int, Color);
struct Panel {
    char pad[0x50];
    Layout layout;
    char gap[0xB0 - 0x54];
    Layout icons;
    char gap2[0xD4 - 0xB4];
    int iconCount;
    char gap3[0xF0 - 0xD8];
    Point pos;
    char gap4[0x10];
    char widget[0x3C];
    char sequence[0x14];
    int row;
    char gap5[12];
    char list[0x130];
    int mode;
    char gap6[0x14];
    unsigned char active;

    void positionAndTint(Color color, Point &point, float y) {
        int i = 0;
        int count = iconCount;
        point.y = y;
        if (i < count) do {
            Layout_SetPartAlpha(&icons, i, color);
            ++i;
        } while (i < iconCount);
    }
};
extern "C" char D_089B8F94[1];
extern "C" const char *D_08A28D9C;
extern "C" void func_089A2CE8(void *, Panel *);
extern "C" void func_088BA8B8(void *);
extern "C" void Layout_Update(Layout *);
extern "C" void func_08874300(void *);
extern "C" void func_0888CE88(Layout *);
extern "C" void func_0889ABC8();
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" void func_0889AC90(Panel *panel)
{
    func_089A2CE8(panel->sequence, panel);
    if (panel->mode == 4)
        func_088BA8B8(panel->widget);
    Layout_Update(&panel->layout);
    func_08874300(panel->list);
    func_0888CE88(&panel->icons);
    int *row = &panel->row;
    Color color = Layout_GetPartColorNamed(&panel->layout, D_089B8F94);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, D_08A28D9C), &pos);
    float y = pos.y + *row * 21.0f;
    panel->positionAndTint(color, pos, y);
    panel->pos = pos;
    if (panel->active == 1)
        func_0889ABC8();
}
