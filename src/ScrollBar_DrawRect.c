typedef struct { int f0,f4,color; float x,y,z; } Vertex;
typedef struct { char pad[0x30]; void *texture; int f34, f38; } State;
extern Vertex g_ScrollBarQuad[4];
extern void *memcpy(void *, const void *, unsigned int);
extern void Gfx_DrawPoly(Vertex *, void *, void *, int, int, int, float, float);
void ScrollBar_DrawRect(State *s, int color, float x, float y, float dx, float dy)
{
    float base = x;
    Vertex vertices[4];
    float left = base;
    float right = dx + base;
    float top = y;
    int tint = color;
    State *state = s;
    float bottom = dy + y;
    memcpy(vertices, g_ScrollBarQuad, sizeof(vertices));
    vertices[0].color = tint;
    vertices[0].x = left;
    vertices[0].y = bottom;
    vertices[1].color = tint;
    vertices[1].x = right;
    vertices[1].y = bottom;
    vertices[2].color = tint;
    vertices[2].x = left;
    vertices[2].y = top;
    vertices[3].color = tint;
    vertices[3].x = right;
    void *texture = state->texture;
    vertices[3].y = top;
    Gfx_DrawPoly(vertices, texture, 0, -1, state->f34, state->f38, 0.0f, 0.0f);
}
