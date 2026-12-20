typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point() {} Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Size { float w; float h; };
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" Point *func_089986A8(Point *, const Point *, const Point *);
extern "C" Color Layout_GetPartColor(Layout *, int);
extern "C" void Layout_DrawText(Layout *, const Point *, const Size *, const char *, unsigned int, int, unsigned int);
inline Point operator+(const Point &a, const Point &b)
{
    Point r;
    func_089986A8(&r, &a, &b);
    return r;
}
extern "C" void Layout_DrawTextNamed(Layout *layout, const char *part, const Size *size, const char *text, const Point *offset, int limit, unsigned int base, unsigned int color, unsigned char tint)
{
    int index = Layout_FindPart(layout, part);
    if (index < 0) {
        return;
    }
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, index, &pos);
    pos = pos + *offset;
    Color shade;
    Color current;
    unsigned int rgba = color;
    if (!tint) {
        shade = Layout_GetPartColor(layout, index);
        rgba = shade.word;
    } else {
        current = Layout_GetPartColor(layout, index);
        rgba = (current.rgba[3] << 24) | (((rgba >> 16) & 0xFF) << 16) | (((rgba >> 8) & 0xFF) << 8) | (rgba & 0xFF);
    }
    Layout_DrawText(layout, &pos, size, text, rgba, limit, base);
}
