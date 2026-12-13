typedef struct {
    float x;
    float y;
} Point;

typedef struct Layout Layout;
extern int func_088B8188(Layout *, int);
extern int func_088B8228(Layout *);
extern void Text_DrawFormatted(float, float, int, int, int, int, int, int,
                               const char *, int, unsigned int, int,
                               float, float, unsigned int, int, unsigned int, int, int);

void func_088B8670(Layout *layout, const Point *origin, const Point *clip,
                   const char *text, int wrapWidth, int lineHeight, int visibleCount, int fontSize,
                   unsigned int color, int limit, unsigned int base)
{
    int style = func_088B8188(layout, 0);
    if (style < 0) {
        return;
    }

    float left = origin->x;
    float top = origin->y;
    int x = (int)clip->x;
    int y = (int)clip->y;
    const float scale = 1.0f;
    int font = func_088B8228(layout);
    Text_DrawFormatted(left, top, x, y, wrapWidth, lineHeight, visibleCount, fontSize, text, limit, color, 0,
                       scale, scale, 0x200000, font, base + style, 0, 0);
}
