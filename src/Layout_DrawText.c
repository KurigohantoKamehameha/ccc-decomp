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

void Layout_DrawText(Layout *layout, const Point *origin, const Point *clip,
                   const char *text, unsigned int color, int limit, unsigned int base)
{
    int style = func_088B8188(layout, 0);
    if (style < 0) {
        return;
    }

    float left = (float)(int)origin->x;
    float top = (float)(int)origin->y;
    int x = (int)clip->x;
    int y = (int)clip->y;
    const float scale = 1.0f;
    int font = func_088B8228(layout);
    Text_DrawFormatted(left, top, x, y, 0, 0, 0, 0x18, text, limit, color, 0,
                       scale, scale, 0x200000, font, base + style, 0, 0);
}
