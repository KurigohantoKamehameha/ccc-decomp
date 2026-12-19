struct Vtx {
    float u, v;
    unsigned int color;
    float x, y, z;
};
struct TextObj {
    int f0;
    int f4;
    float f8;
    float fC;
    float f10;
    float f14;
    int f18;
    unsigned int f1C;
    int f20;
    int f24;
    int f28;
    unsigned int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    void *f48;
    struct Vtx *f4C;
    int f50;
    int f54;
};
struct TextObj *func_088E73C4(int);
void func_088E7448(struct TextObj *, int, int);
int Text_Parse(const char *, int, int, int, int, int, int, int, int, int *, int);
void *Text_Expand(const char *, int, int);
struct Vtx *sceGuGetMemory(int);
int Text_Draw(float x, float y, int w, int h, const char *str, int align, unsigned int color, float sx, float sy, int f18, unsigned int f1C, int a7, int s5, int s4, int s3) {
    if (str) {
        struct TextObj *o = func_088E73C4(0x58);
        if (o) {
            int len;
            int i;
            func_088E7448(o, a7, s5);
            o->f0 = 4;
            o->f10 = sx;
            o->f14 = sy;
            o->f8 = (float)(int)x;
            o->fC = (float)(int)y;
            o->f28 = align;
            o->f18 = f18;
            o->f1C = f1C;
            o->f24 = -1;
            o->f30 = 0;
            o->f34 = 0;
            o->f38 = -1;
            o->f2C = color;
            o->f44 = 0;
            o->f50 = s4;
            o->f54 = s3;
            if (w == -1) o->f3C = 0x10; else o->f3C = w;
            if (h == -1) o->f40 = 0x18; else o->f40 = h;
            o->f20 = Text_Parse(str, o->f3C, o->f40, -1, -1, 0, 0, 0, 0, &len, 10);
            o->f48 = Text_Expand(str, 0, len + 1);
            o->f4C = sceGuGetMemory(o->f20 * 0x60);
            for (i = 0; i < o->f20 * 4; i++) {
                o->f4C[i].color = color;
            }
            return 1;
        }
    }
    return 0;
}
