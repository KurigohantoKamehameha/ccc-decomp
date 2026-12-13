struct Point {
    float x, y;
};

extern "C" void Text_Draw(float, float, int, int, const char *, int, unsigned int, float, float, int, unsigned int, int, int, int, int);

extern "C" void func_088BA63C(const Point *origin, const Point *scale, const Point *clip,
                              const char *text, unsigned int color, int font, int style, int align)
{
    Point at = *clip;
    Point pos = *origin;
    Point size = *scale;
    Point scaled = size;
    Text_Draw(pos.x, pos.y, (int)at.x, (int)at.y, text, align, color, scaled.x, scaled.y, 0, 0x200000, font, style, 0, 0);
}
