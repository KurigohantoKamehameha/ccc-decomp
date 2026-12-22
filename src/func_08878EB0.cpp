struct Vtx { float u, v; int color; float x, y, z; };
struct Gauge { float x, y; char p8[8]; float w, h; char p18[8]; float rate; int f24, f28, f2C; int color; };
extern "C" const Vtx D_08A28920[4];
extern "C" void *memcpy(void *, const void *, unsigned int);
extern "C" void Gfx_DrawPoly(Vtx *, float, float, float, int, int, int, int, int);
extern "C" void func_08878EB0(Gauge *g)
{
    Vtx q[4];
    memcpy(q, D_08A28920, sizeof(q));
    q[0].color = g->color;
    q[0].y = g->h;
    q[1].color = g->color;
    q[1].x = (g->w * g->rate);
    q[1].y = g->h;
    q[2].color = g->color;
    q[3].color = g->color;
    q[3].x = (g->w * g->rate);
    Gfx_DrawPoly(q, g->x, g->y, g->y, 0, 0, g->f24, g->f28, g->f2C);
}
