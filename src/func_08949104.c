typedef struct V3 { float x, y, z; } V3;
typedef struct Spr { char pad[0xC8]; short a; short b; char padCC[0x100 - 0xCC]; V3 pos; char pad10C[0x1A4 - 0x10C]; int layer; char pad1A8[0x23E - 0x1A8]; short id; } Spr;
typedef struct Ctx { char pad[0xF4]; int fF4; int fF8; } Ctx;
typedef struct Cam { char pad[0x90]; short flags; char pad92[0x120 - 0x92]; float sx, sy; } Cam;
typedef struct Img { char pad[0x40]; int f40; } Img;
extern unsigned char D_08AF08AC;
extern void func_08953420(void *, int, int, int);
extern int func_08944860(void *);
extern void func_089497F8(Spr *, int);
extern Img *func_0894D86C(int);
extern Cam *func_08944184(void);
extern void func_0893FF88(int, unsigned char, Img *, int, void *, float, float);
void func_08949104(Spr *s, Ctx *c, void *dst)
{
    unsigned int n = 0;
    V3 v;
    Img *img;
    if (s->a >= 0) {
        func_08953420(dst, s->a, 0, c->fF4);
        n = 1;
    }
    if (s->b >= 0) {
        func_08953420(dst, s->b, 0, c->fF8);
        n = (n + 1) & 0xFF;
    }
    func_089497F8(s, func_08944860((char *)s + 0xC0));
    if (D_08AF08AC != n)
        D_08AF08AC = n;
    v = s->pos;
    img = func_0894D86C(s->id);
    int zoom = (unsigned int)(func_08944184()->flags & 4) >> 2;
    if (zoom) {
        v.x *= func_08944184()->sx;
        v.y *= func_08944184()->sy;
    }
    func_0893FF88(s->layer, (int)v.z, img, n, &img->f40, v.y, v.x);
}
