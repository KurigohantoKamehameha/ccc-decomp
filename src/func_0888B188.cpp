typedef union { unsigned int word; unsigned char rgba[4]; } Color;
struct Layout { void *handle; };
struct Point { float x; float y; Point(float px, float py) : x(px), y(py) {} } __attribute__((aligned(16)));
struct Size { float w; float h; };
struct Hud { char pad[0x180]; Layout layout; char pad2[0x480 - 0x184]; char chunk[1]; };
extern "C" Size D_08B64F60;
extern "C" float D_089BB8B0;
extern "C" const char *D_08A28B90;
extern "C" const char *Chunk_Find(void *, int);
extern "C" int Text_Measure(const char *, int, int);
extern "C" Color Layout_GetPartColorNamed(Layout *, const char *);
extern "C" int Layout_FindPart(Layout *, const char *);
extern "C" void Layout_GetPartPos(Layout *, int, Point *);
extern "C" int func_088B81C8(Layout *, const char *);
extern "C" void Layout_DrawText(Layout *, const Point *, const Size *, const char *, Color, int, unsigned int);
extern "C" void func_0888B188(Hud *hud, int id, int fallback, const char *part)
{
    bool lit = true;
    Layout *layout = &hud->layout;
    int key = id;
    if (key < 0) {
        key = fallback;
        lit = false;
    }
    const char *text = Chunk_Find(hud->chunk, key);
    float width = Text_Measure(text, (int)D_089BB8B0, 0);
    Point pos(0.0f, 0.0f);
    Layout_GetPartPos(layout, Layout_FindPart(layout, part), &pos);
    pos.x = pos.x - width + D_08B64F60.w;
    pos.y = pos.y - D_08B64F60.h * 0.5f + D_08B64F60.h;
    Color color = Layout_GetPartColorNamed(layout, part);
    color.rgba[0] = 0xF0;
    color.rgba[1] = 0xF0;
    color.rgba[2] = 0xF0;
    if (!lit) {
        color.rgba[3] = color.rgba[3] >> 1;
    }
    int depth = func_088B81C8(layout, D_08A28B90) + 1;
    Layout_DrawText(layout, &pos, &D_08B64F60, text, color, 0, depth + 1);
}
