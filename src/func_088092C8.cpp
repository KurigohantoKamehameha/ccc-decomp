extern "C" {
struct __attribute__((aligned(16))) Mat4 { float m[16]; };
struct __attribute__((aligned(16))) Vec { float x, y, z; int w; };
struct Sh { char p[0x10]; float f10; };
struct Actor { char p[0x3F0]; char anim[0x144]; unsigned char alpha; char q[0x413]; Sh *sh; };
struct Field { char p[0x50]; int id; };
int func_0883CCC4(void);
Field *Field_Get(void);
int func_0896B284(int);
int func_08996A84(void);
void func_0899699C(int);
void sceGuBlendFunc(int, int, int, int, int);
void sceGuTexFunc(int, int);
void sceGuDisable(int, int);
void sceGuEnable(int);
void sceGuDepthMask(int);
void Vfpu_Mat4Identity(Mat4 *);
void sceGuSetMatrix(int, Mat4 *);
void sceGuAmbient(int);
void func_088FCF98(void *, int, Mat4 *);
extern const double D_089A8078;
void func_088F8FE4(int, float, Vec *, int, int, int);
void sceGuSetAllStatus(int);
void func_088092C8(Actor *a, int state, float y)
{
    int color = 0xFF502800;
    int id = -1;
    int x = func_0883CCC4();
    if (x >= 0)
        id = x;
    else {
        Field *f = Field_Get();
        if (f)
            id = f->id;
    }
    int c = func_0896B284(id);
    int none = -1;
    if (c == none)
        return;
    if (c)
        color = c;
    int st = 0;
    Vec p;
    Mat4 m;
    if (state) {
        st = func_08996A84();
        func_0899699C(9);
        func_0899699C(5);
        sceGuBlendFunc(0, 2, 3, 0, 0);
        sceGuTexFunc(0, 1);
        sceGuDisable(7, 0);
        sceGuEnable(1);
        sceGuDepthMask(1);
        Vfpu_Mat4Identity(&m);
        sceGuSetMatrix(2, &m);
        sceGuAmbient(-1);
    }
    func_088FCF98(a->anim, 0, &m);
    p.x = m.m[12];
    p.y = y;
    p.z = m.m[14];
    p.y += 0.01f;
    int al = (float)(unsigned int)((color >> 24) & 0xFF) * ((float)a->alpha / 255.0f);
    int col = (al & 0xFF) << 24 | ((color >> 16) & 0xFF) << 16 | ((color >> 8) & 0xFF) << 8 | (color & 0xFF);
    func_088F8FE4(0, a->sh->f10 * 0.5f * D_089A8078, &p, 12, col, 0);
    if (state)
        sceGuSetAllStatus(st);
}
}
