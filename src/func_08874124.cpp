typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point() {} Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" Point *func_089986A8(Point *, const Point *, const Point *);
inline Point operator+(const Point &a, const Point &b)
{
    Point r;
    func_089986A8(&r, &a, &b);
    return r;
}
inline Point &operator+=(Point &pos, const Point &offset)
{
    pos = pos + offset;
    return pos;
}

struct Panel {
    char pad[0x10];
    Layout layout;
    char gap[0x70 - 0x14];
    Layout icons;
    char gap2[0xB0 - 0x74];
    Point pos;
    char gap3[0x10];
    Point offset;
    char gap4[0x1C];
    int mode;
    int step;
    int shifted;
    char gap5[12];
    int value;
};

extern "C" const char *D_08A287AC;
extern "C" const char D_089B4E20[1];
extern "C" void func_088B7218(Layout *, const char *, Point *);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" void func_088B8848(Layout *, int);
extern "C" void func_088B81F8(Layout *, int);

inline Color GetPartColor(Layout *layout, const char *part)
{
    return Layout_GetPartColorNamed(layout, part);
}

extern "C" void func_08874124(Panel *panel)
{
    if (panel->mode == 3 || panel->mode == 4 || panel->mode == 5 || panel->mode == 6) {
        Point pos(0.0f, 0.0f);
        Layout_GetPartPos(&panel->layout, Layout_FindPart(&panel->layout, D_08A287AC), &pos);
        Point shift(0.0f, 0.0f);
        if (panel->shifted == 1) shift.y = 20.0f;
        func_088B7218(&panel->layout, D_089B4E20, &shift);
        GetPartColor(&panel->layout, D_08A287AC);
        func_088B8848(&panel->icons, 14);
        func_088B81F8(&panel->icons, panel->value);
        pos += shift;
        pos += panel->offset;
        panel->pos = pos;
    }
}
